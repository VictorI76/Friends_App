#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "users.h"
#include "posts.h"
#include "utilities.h"
#include "hash_table.h"

void post_free(void *post_addr)
{
	post *this_post = post_addr;
	if (this_post->title)
		free(this_post->title);
	this_post->title = NULL;
	if (this_post->events)
		tr_free(&this_post->events);
	free(post_addr);
}

int post_sort_func(void *post_a_ptr, void *post_b_ptr)
{
	post *post_a = post_a_ptr;
	post *post_b = post_b_ptr;
	return post_a->id < post_b->id;
}

int post_equals_id(void *this, void *id)
{
	post *this_post = this;
	int post_id = *(int *)id;
	return this_post->id == post_id;
}

post post_root_repost(void)
{
	post root_repost;
	root_repost.events = NULL;
	root_repost.id = 0;
	root_repost.title = NULL;
	root_repost.user_id = -1;
	return root_repost;
}

post *post_create(char *title, int user_id)
{
	static int post_id;
	post_id++;
	post *this_post = malloc(sizeof(post));
	DIE(!this_post, "Post allocation failed");
	this_post->id = post_id;
	this_post->title = NULL;
	this_post->events = NULL;
	if (title) {
		this_post->title = str_copy(title);
		this_post->events = tr_tree_create(sizeof(post),
										   post_free, post_sort_func);
		post root_repost = post_root_repost();
		tr_insert(this_post->events, NULL, &root_repost, NULL);
	}
	this_post->user_id = user_id;
	return this_post;
}

dll_node *post_push(dll_list *posts, char *title, int user_id)
{
	post *this_post = post_create(title, user_id);
	dll_node *post_node = dll_push_back(posts, this_post);
	free(this_post);
	return post_node;
}

void posts_create_command(dll_list *posts, char *cmd)
{
	cmd = strtok(NULL, "\n ");
	char *user_name = str_copy(cmd);
	cmd = strtok(NULL, "\n");
	char *title = str_copy(cmd);
	printf(POST_CREATE_MSG, title, user_name);
	post_push(posts, title, get_user_id(user_name));
	free(user_name);
	free(title);
}

ll_node *post_push_repost(dll_list *posts, int user_id,
						  int post_id, int repost_id)
{
	dll_node *post_node = dll_find_first(posts, &post_id, post_equals_id);
	post *this_post = post_node->data;
	post *repost_ptr = post_create(NULL, user_id);
	post repost = *repost_ptr;
	free(repost_ptr);
	if (!repost_id)
		return tr_insert_child(this_post->events,
							   this_post->events->root, &repost);
	return tr_insert(this_post->events, &repost_id,
					 &repost, post_equals_id);
}

void posts_repost_command(dll_list *posts, char *cmd)
{
	cmd = strtok(NULL, "\n ");
	char *user_name = str_copy(cmd);
	cmd = strtok(NULL, "\n ");
	int post_id = atoi(cmd);
	cmd = strtok(NULL, "\n ");
	int repost_id = 0;
	if (cmd)
		repost_id = atoi(cmd);
	tr_node *repost_node = post_push_repost(posts, get_user_id(user_name),
											post_id, repost_id)->data;
	post *repost = repost_node->data;
	printf(POST_REPOST_MSG, repost->id, user_name);
	free(user_name);
}

void post_trace_ids(void *repost_adr, void *list_adr)
{
	post *repost = repost_adr;
	dll_list *list = list_adr;
	dll_push_back(list, &repost->id);
}

void posts_common_repost_command(dll_list *posts, char *cmd)
{
	(void)posts;
	cmd = strtok(NULL, "\n");
	int post_id, repost_id1, repost_id2;
	int param_nr = sscanf(cmd, "%d %d %d", &post_id, &repost_id1, &repost_id2);
	if (param_nr < 3)
		return;
	dll_node *post_node = dll_find_first(posts, &post_id, post_equals_id);
	post *this_post = post_node->data;
	dll_list *trace1 = dll_create(sizeof(int), free);
	dll_list *trace2 = dll_create(sizeof(int), free);
	tr_for_each_parent(tr_find_first(this_post->events, &repost_id1,
									 post_equals_id),
					   trace1, post_trace_ids);
	tr_for_each_parent(tr_find_first(this_post->events, &repost_id2,
									 post_equals_id),
					   trace2, post_trace_ids);
	int is_root = 0, common_id = this_post->id;
	while (1) {
		int node_id1 = *(int *)dll_front(trace1);
		int node_id2 = *(int *)dll_front(trace2);
		if (!node_id1 || !node_id2) {
			is_root = 1;
			break;
		}
		if (node_id1 == node_id2)
			break;
		if (node_id1 < node_id2)
			dll_pop_front(trace2);
		if (node_id1 > node_id2)
			dll_pop_front(trace1);
	}
	if (!is_root)
		common_id = *(int *)dll_front(trace1);
	dll_free(&trace1);
	dll_free(&trace2);
	printf(POST_COMMON_MSG, repost_id1, repost_id2, common_id);
}

void post_print_reposts(void *this, void *other)
{
	(void)other;
	post *this_post = this;
	if (!this_post->id)
		return;
	printf(POST_GET_REPOST, this_post->id, get_user_name(this_post->user_id));
}

void posts_get_reposts_command(dll_list *posts, char *cmd)
{
	cmd = strtok(NULL, "\n ");
	int post_id = atoi(cmd), repost_id = 0;
	cmd = strtok(NULL, "\n ");
	if (cmd)
		repost_id = atoi(cmd);
	dll_node *post_node = dll_find_first(posts, &post_id, post_equals_id);
	post *this_post = post_node->data;
	if (!repost_id) {
		printf(POST_GET_POST, this_post->title,
			   get_user_name(this_post->user_id));
		tr_for_each(this_post->events, NULL, post_print_reposts);
		return;
	}
	tr_node *repost = tr_find_first(this_post->events,
									&repost_id, post_equals_id);
	__tr_for_each(repost, NULL, post_print_reposts);
}

char *post_gen_like_key(int user_id, int post_id)
{
	char buffer[18];
	sprintf(buffer, "%d %d", user_id, post_id);
	return str_copy(buffer);
}

int post_like(database db, int user_id, int post_id, int repost_id)
{
	ht_map *likes = db.likes;
	ht_map *like_count = db.like_count;
	int liked_post = repost_id ? repost_id : post_id;
	int was_liked = 0;
	char *like_key = post_gen_like_key(user_id, post_id);
	ll_node *like_node = ht_has_key(likes, like_key);
	ll_node *post_node = ht_has_key(like_count, &liked_post);
	if (like_node) {
		// enters only if user wants to unlike a post

		ht_data *data = post_node->data;
		int post_likes = *(int *)data->value - 1;
		// updates the like count
		ht_put(like_count, &liked_post, sizeof(int),
			   &post_likes, sizeof(int));
		// removes the like
		ht_remove_entry(likes, like_key);
	} else {
		// enters only if user wants to like a post

		was_liked = 1;
		if (!post_node) {
			// enters only if it's the first time a post gets a like

			int zero_value = 0;
			post_node = ht_put(like_count, &liked_post, sizeof(int),
							   &zero_value, sizeof(int));
		}
		ht_data *data = post_node->data;
		int post_likes = *(int *)data->value + 1;
		// updates the like count
		ht_put(like_count, &liked_post, sizeof(int),
			   &post_likes, sizeof(int));
		// adds the like
		ht_put(likes, like_key, strlen(like_key) + 1,
			   &liked_post, sizeof(int));
	}
	free(like_key);
	return was_liked;
}

void posts_like_command(database db, char *cmd)
{
	dll_list *posts = db.posts;
	cmd = strtok(NULL, "\n ");
	char *user_name = str_copy(cmd);
	int user_id = get_user_id(user_name);
	cmd = strtok(NULL, "\n ");
	int post_id = atoi(cmd);
	cmd = strtok(NULL, "\n");
	int repost_id = cmd ? atoi(cmd) : 0;
	int was_liked = post_like(db, user_id, post_id, repost_id);
	post *this_post = dll_find_first(posts, &post_id, post_equals_id)->data;
	printf(repost_id ? POST_LIKE_REPOST : POST_LIKE_POST,
		   user_name, was_liked ? "liked" : "unliked", this_post->title);
	free(user_name);
}

int post_get_likes(ht_map *like_count, int post_id)
{
	if (!post_id)
		return 0;
	int *likes_ptr = ht_get(like_count, &post_id);
	return likes_ptr ? *likes_ptr : 0;
}

void posts_get_likes_command(database db, char *cmd)
{
	dll_list *posts = db.posts;
	ht_map *like_count = db.like_count;
	cmd = strtok(NULL, "\n ");
	int post_id = atoi(cmd), repost_id = 0;
	cmd = strtok(NULL, "\n");
	if (cmd)
		repost_id = atoi(cmd);
	int likes = post_get_likes(like_count, repost_id ? repost_id : post_id);
	post *this_post = dll_find_first(posts, &post_id, post_equals_id)->data;
	if (repost_id) {
		printf(POST_GET_LIKES_REPOST, repost_id, likes);
		return;
	}
	printf(POST_GET_LIKES_POST, this_post->title, likes);
}

void post_max_likes(void *this, void *other)
{
	ht_map *like_count = *(ht_map **)other;
	int max_post = *(int *)(other + sizeof(ht_map *));
	post *this_post = this;
	int post_id = this_post->id;
	int max_post_likes = post_get_likes(like_count, max_post);
	int this_post_likes = post_get_likes(like_count, post_id);
	if (max_post_likes < this_post_likes ||
		(max_post_likes == this_post_likes && max_post > post_id))
		memcpy(other + sizeof(ht_map *), &post_id, sizeof(int));
}

void posts_ratio_command(database db, char *cmd)
{
	dll_list *posts = db.posts;
	cmd = strtok(NULL, "\n ");
	int post_id = atoi(cmd);

	unsigned char params[sizeof(ht_map *) + sizeof(int)];
	memcpy(params, &db.like_count, sizeof(ht_map *));
	memcpy(params + sizeof(ht_map *), &post_id, sizeof(int));

	post *this_post = dll_find_first(posts, &post_id, post_equals_id)->data;
	tr_for_each(this_post->events, params, post_max_likes);

	int max_post = *(int *)(params + sizeof(ht_map *));

	if (max_post == post_id || !max_post) {
		printf(POST_RATIO_ORIGINAL);
		return;
	}
	printf(POST_RATIO_REPOST, post_id, max_post);
}

void posts_delete_command(database db, char *cmd)
{
	cmd = strtok(NULL, "\n ");
	int post_id = atoi(cmd);
	int repost_id = 0;
	cmd = strtok(NULL, "\n");
	if (cmd)
		repost_id = atoi(cmd);
	dll_node *post_node = dll_find_first(db.posts, &post_id, post_equals_id);
	post *this_post = post_node->data;

	if (!repost_id) {
		printf(POST_DELETE_POST, this_post->title);
		tr_free(&this_post->events);
		dll_pop_by_address(db.posts, post_node);
		return;
	}
	tr_remove(this_post->events, &repost_id, post_equals_id);
	printf(POST_DELETE_REPOST, repost_id, this_post->title);
}

void handle_input_posts(database db, char *input)
{
	dll_list *posts = db.posts;
	char *commands = strdup(input);
	char *cmd = strtok(commands, "\n ");

	if (!cmd)
		return;

	if (!strcmp(cmd, "create"))
		posts_create_command(posts, cmd);
	else if (!strcmp(cmd, "repost"))
		posts_repost_command(posts, cmd);
	else if (!strcmp(cmd, "common-repost"))
		posts_common_repost_command(posts, cmd);
	else if (!strcmp(cmd, "like"))
		posts_like_command(db, cmd);
	else if (!strcmp(cmd, "ratio"))
		posts_ratio_command(db, cmd);
	else if (!strcmp(cmd, "delete"))
		posts_delete_command(db, cmd);
	else if (!strcmp(cmd, "get-likes"))
		posts_get_likes_command(db, cmd);
	else if (!strcmp(cmd, "get-reposts"))
		posts_get_reposts_command(posts, cmd);

	free(commands);
}
