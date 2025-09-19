#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "friends.h"
#include "users.h"

void handle_input_friends(char *input, gr_graph *user_graph)
{
	char *commands = strdup(input);
	char *cmd = strtok(commands, "\n ");

	if (!cmd)
		return;

	if (!strcmp(cmd, "add")) {
		char *user1 = strtok(0, "\n ");
		char *user2 = strtok(0, "\n ");
		add_user(user1, user2, user_graph);
	} else if (!strcmp(cmd, "remove")) {
		char *user1 = strtok(0, "\n ");
		char *user2 = strtok(0, "\n ");
		remove_user(user1, user2, user_graph);
	} else if (!strcmp(cmd, "suggestions")) {
		char *user1 = strtok(0, "\n ");
		friends_suggestions(user1, user_graph);
	} else if (!strcmp(cmd, "distance")) {
		char *user1 = strtok(0, "\n ");
		char *user2 = strtok(0, "\n ");
		friends_distance(user1, user2, user_graph);
	} else if (!strcmp(cmd, "common")) {
		char *user1 = strtok(0, "\n ");
		char *user2 = strtok(0, "\n ");
		common_friends(user1, user2, user_graph);
	} else if (!strcmp(cmd, "friends")) {
		char *user1 = strtok(0, "\n ");
		friends_number(user1, user_graph);
	} else if (!strcmp(cmd, "popular")) {
		char *user1 = strtok(0, "\n ");
		most_popular(user1, user_graph);
	}
	free(commands);
}

void add_user(char *user1, char *user2, gr_graph *user_graph)
{
	int user_id1 = get_user_id(user1);
	int user_id2 = get_user_id(user2);
	if (user_id1 == (uint16_t)-1 && user_id2 == (uint16_t)-1) {
		printf("Please introduce valid names\n");
		return;
	}

	gr_push(user_graph, user_id1, user_id2);
	printf("Added connection %s - %s\n", user1, user2);
}

void remove_user(char *user1, char *user2, gr_graph *user_graph)
{
	int user_id1 = get_user_id(user1);
	int user_id2 = get_user_id(user2);
	if (user_id1 == (uint16_t)-1 && user_id2 == (uint16_t)-1) {
		printf("Pleas introduce valid Names!\n");
		return;
	}

	if (gr_pop(user_graph, user_id1, user_id2))
		printf("Removed connection %s - %s\n", user1, user2);
	else
		printf("Connection didn't exist!\n");
}

void friends_suggestions(char *user1, gr_graph *user_graph)
{
	if (get_user_id(user1) == (uint16_t)-1) {
		printf("Pleas introduce valid Names!\n");
		return;
	}

	int suggest[MAX_PEOPLE] = {0};
	int id1 = get_user_id(user1);

	ll_list *friends_list = user_graph->nodes[id1];

	if (friends_list->size == 0) {
		printf("%s has no friends!\n", user1);
		return;
	}

	ll_node * friend = friends_list->head;
	for (; friend; friend = friend->next) {
		ll_list *suggest_fiends = user_graph->nodes[*((int *)friend->data)];
		ll_node *suggested_friend = suggest_fiends->head;
		for (; suggested_friend; suggested_friend = suggested_friend->next)
			suggest[*((int *)suggested_friend->data)]++;

		suggest[*((int *)friend->data)] = -999999;
	}

	suggest[id1] = -999999;

	int have_suggestion = 0;
	for (int i = 0; i < MAX_PEOPLE; i++)
		if (suggest[i] > 0)
			have_suggestion = 1;

	if (!have_suggestion) {
		printf("There are no suggestions for %s\n", user1);
		return;
	}

	printf("Suggestions for %s:\n", user1);
	for (int i = 0; i < MAX_PEOPLE; i++)
		if (suggest[i] > 0)
			printf("%s\n", get_user_name(i));
}

void friends_number(char *user1, gr_graph *user_graph)
{
	if (get_user_id(user1) == (uint16_t)-1) {
		printf("Pleas introduce valid Names!\n");
		return;
	}

	ll_list *friends_list = user_graph->nodes[get_user_id(user1)];
	printf("%s has %d friends\n", user1, friends_list->size);
}

void most_popular(char *user1, gr_graph *user_graph)
{
	if (get_user_id(user1) == (uint16_t)-1) {
		printf("Please introduce valid names\n");
		return;
	}

	ll_list *friends_list = user_graph->nodes[get_user_id(user1)];

	int max_friends = friends_list->size;
	int user_id = get_user_id(user1);
	int max_id = user_id;

	ll_node *friend = friends_list->head;
	for (; friend; friend = friend->next) {
		ll_list *friend_list = user_graph->nodes[*((int *)friend->data)];

		if (max_friends < friend_list->size) {
			max_friends = friend_list->size;
			max_id = *((int *)friend->data);
		}
	}

	if (max_id != user_id)
		printf("%s is the most popular friend of %s\n",
			   get_user_name(max_id), get_user_name(user_id));
	else
		printf("%s is the most popular\n", get_user_name(user_id));
}

void common_friends(char *user1, char *user2, gr_graph *user_graph)
{
	int user_id1 = get_user_id(user1);
	int user_id2 = get_user_id(user2);
	if (user_id1 == (uint16_t)-1 && user_id2 == (uint16_t)-1) {
		printf("Pleas introduce valid Names!\n");
		return;
	}

	ll_list *friends_user1 = user_graph->nodes[user_id1];
	ll_list *friends_user2 = user_graph->nodes[user_id2];

	int friends[MAX_PEOPLE] = {0};
	int have_common = 0;
	ll_node *friend = friends_user1->head;
	for (; friend; friend = friend->next)
		friends[*((int *)friend->data)]++;

	friend = friends_user2->head;
	for (; friend; friend = friend->next) {
		friends[*((int *)friend->data)]++;

		if (friends[*((int *)friend->data)] == 2)
			have_common = 1;
	}

	if (!have_common) {
		printf("No common friends for %s and %s\n", user1, user2);
		return;
	}

	printf("The common friends between %s and %s are:\n", user1, user2);
	for (int i = 0; i < MAX_PEOPLE; i++)
		if (friends[i] == 2)
			printf("%s\n", get_user_name(i));
}

void friends_distance(char *user1, char *user2, gr_graph *user_graph)
{
	int user_id1 = get_user_id(user1);
	int user_id2 = get_user_id(user2);
	if (user_id1 == (uint16_t)-1 && user_id2 == (uint16_t)-1) {
		printf("Pleas introduce valid Names!\n");
		return;
	}

	int visited[MAX_PEOPLE] = {0};
	int dist[MAX_PEOPLE] = {0};

	int id1 = get_user_id(user1);
	int id2 = get_user_id(user2);

	dll_list *queue = dll_create(sizeof(int), free);

	dll_push_back(queue, &id1);

	visited[id1] = 1;

	while (!dll_is_empty(queue)) {
		int id = *((int *)dll_front(queue));
		dll_pop_front(queue);

		ll_list *friend_list = user_graph->nodes[id];
		ll_node *friend = friend_list->head;
		for (; friend; friend = friend->next)
			if (visited[*((int *)friend->data)] == 0) {
				visited[*((int *)friend->data)] = 1;
				dll_push_back(queue, friend->data);
				dist[*((int *)friend->data)] = dist[id] + 1;
			}
	}

	dll_free(&queue);

	if (!dist[id2]) {
		printf("There is no way to get from %s to %s\n", user1, user2);
		return;
	}

	printf("The distance between %s - %s is %d\n", user1, user2, dist[id2]);
}
