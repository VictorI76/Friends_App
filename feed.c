#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "feed.h"

void feed(char *user, int size, database db)
{
	int friends[520] = {0};
	int user_id = get_user_id(user);
	friends[user_id] = 1;
	ll_list *friend_list = db.user_graph->nodes[user_id];
	for (ll_node * friend = friend_list->head; friend; friend = friend->next)
		friends[*((int *)friend->data)] = 1;

	dll_node *posts = db.posts->tail;
	for (int i = size; posts && i > 0; posts = posts->prev, i--)
		if (friends[((post *)posts->data)->user_id] == 1)
			printf("%s: %s\n", get_user_name(((post *)posts->data)->user_id),
				   ((post *)posts->data)->title);
}

int compare_user_id(void *id1, void *id2)
{
	int post_user_id = ((post *)id1)->user_id;
	int user_id = *(int *)id2;
	return post_user_id == user_id;
}

void profile(char *user, database db)
{
	int user_id = get_user_id(user);

	for (dll_node *posts = db.posts->head; posts; posts = posts->next)
		if (((post *)posts->data)->user_id == user_id)
			printf("Posted: %s\n", ((post *)posts->data)->title);

	for (dll_node *posts = db.posts->head; posts; posts = posts->next) {
		tr_tree *tree = ((post *)posts->data)->events;
		if (tr_find_first(tree, &user_id, &compare_user_id))
			printf("Reposted: %s\n", ((post *)posts->data)->title);
	}
}

int compare_post_id(void *id1, void *id2)
{
	int post_user_id = ((post *)id1)->id;
	int user_id = *(int *)id2;
	return post_user_id == user_id;
}

void friends_reposts(char *user, int post_id, database db)
{
	dll_node *serched_post = dll_find_first(db.posts,
											&post_id, &compare_post_id);

	ll_list *friend_list = db.user_graph->nodes[get_user_id(user)];
	for (ll_node * friend = friend_list->head; friend; friend = friend->next) {
		tr_tree *tree = ((post *)serched_post->data)->events;
		if (tr_find_first(tree, friend->data, &compare_user_id))
			printf("%s\n", get_user_name(*((int *)friend->data)));
	}
}

void feed_free_group(void *group)
{
	dll_list *list = group;
	dll_free(&list);
}

int feed_is_group_friend(gr_graph *graph, dll_list *group,
						 int possible_friend)
{
	for (dll_node *nav = group->head; nav; nav = nav->next) {
		if (!gr_exists(graph, possible_friend, *(int *)nav->data))
			return 0;
	}
	return 1;
}

int feed_equal_ints(void *a, void *b)
{
	return *(int *)a == *(int *)b;
}

int feed_sort_cond_ints(void *a, void *b)
{
	return *(int *)a <= *(int *)b;
}

char *feed_group_to_string(dll_list *group)
{
	char buffer[MAX_PEOPLE * 4];
	char *buff_p = buffer;
	for (dll_node *nav = group->head; nav; nav = nav->next) {
		sprintf(buff_p, "%d ", *(int *)nav->data);
		buff_p += strlen(buff_p);
	}
	return str_copy(buffer);
}

void feed_push_groups(gr_graph *graph, dll_list *q,
					  dll_list *group, ht_map *prev_groups)
{
	int last_friend = *(int *)dll_back(group);
	ll_list *friend_list = graph->nodes[last_friend];
	ll_node *nav = friend_list->head;
	for (; nav; nav = nav->next) {
		int possible_friend = *(int *)nav->data;
		if (!feed_is_group_friend(graph, group, possible_friend))
			continue;
		dll_node *inserted = dll_insert_sorted(group, &possible_friend,
											   feed_sort_cond_ints);
		char *group_string = feed_group_to_string(group);

		if (!ht_has_key(prev_groups, group_string)) {
			dll_list *new_group = dll_copy(group);
			dll_push_back(q, new_group);
			free(new_group);
			char *empty = "";
			ht_put(prev_groups, group_string,
				   strlen(group_string) + 1, empty, 1);
		}
		dll_pop_by_address(group, inserted);
		free(group_string);
	}
}

void feed_common_group_print(void *id_addr)
{
	int id = *(int *)id_addr;
	char *user_name = get_user_name(id);
	printf("%s\n", user_name);
}

void feed_common_group_command(gr_graph *graph, char *cmd)
{
	cmd = strtok(NULL, "\n ");
	char *user_name = str_copy(cmd);
	int user_id = get_user_id(user_name);
	ht_map *prev_groups = ht_create(DEFAULT_HMAX, hash_function_string,
									compare_function_strings, ht_shallow_free);
	dll_list *q = dll_create(sizeof(dll_list), feed_free_group);
	dll_list *initial_group = dll_create(sizeof(int), free);
	dll_list *max_group = dll_copy(initial_group);
	dll_push_back(initial_group, &user_id);
	dll_push_back(q, initial_group);
	free(initial_group);
	while (!dll_is_empty(q)) {
		dll_list *current_group = dll_front(q);
		if (dll_size(current_group) > dll_size(max_group)) {
			dll_free(&max_group);
			max_group = dll_copy(current_group);
		}
		feed_push_groups(graph, q, current_group, prev_groups);
		dll_pop_front(q);
	}
	printf(COMMON_GROUP_MSG, user_name);
	dll_for_each(max_group, feed_common_group_print);
	dll_free(&max_group);
	dll_free(&q);
	ht_free(&prev_groups);
	free(user_name);
}

void handle_input_feed(database db, char *input)
{
	char *commands = strdup(input);
	char *cmd = strtok(commands, "\n ");

	if (!cmd)
		return;

	if (!strcmp(cmd, "feed")) {
		char *user = strtok(NULL, "\n ");
		char *size_char = strtok(NULL, "\n ");
		int size = atoi(size_char);
		feed(user, size, db);
	} else if (!strcmp(cmd, "view-profile")) {
		char *user = strtok(NULL, "\n ");
		profile(user, db);
	} else if (!strcmp(cmd, "friends-repost")) {
		char *user = strtok(NULL, "\n ");
		char *post_id_char = strtok(NULL, "\n ");
		int post_id = atoi(post_id_char);
		friends_reposts(user, post_id, db);
	} else if (!strcmp(cmd, "common-group")) {
		feed_common_group_command(db.user_graph, cmd);
	}

	free(commands);
}
