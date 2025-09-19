/**
 * The entrypoint of the homework. Every initialization must be done here
*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "users.h"
#include "friends.h"
#include "posts.h"
#include "feed.h"
#include "utilities.h"
#include "database.h"

/**
 * Initializes every task based on which task we are running
*/
void init_tasks(void)
{
	#ifdef TASK_1

	#endif

	#ifdef TASK_2

	#endif

	#ifdef TASK_3

	#endif
}

/**
 * Entrypoint of the program, compiled with different defines for each task
*/
int main(void)
{
	init_users();

	init_tasks();

	database db;
	db.posts = dll_create(sizeof(post), post_free);
	db.likes = ht_create(DEFAULT_HMAX, hash_function_string,
						 compare_function_strings, ht_shallow_free);
	db.like_count = ht_create(DEFAULT_HMAX, hash_function_int,
							  compare_function_ints, ht_shallow_free);
	db.user_graph = gr_create(MAX_PEOPLE, 0, 1);

	char *input = (char *)malloc(MAX_COMMAND_LEN * sizeof(char));
	while (1) {
		// If fgets returns null, we reached EOF
		if (!fgets(input, MAX_COMMAND_LEN, stdin))
			break;

		#ifdef TASK_1
		handle_input_friends(input, db.user_graph);
		#endif

		#ifdef TASK_2
		handle_input_posts(db, input);
		#endif

		#ifdef TASK_3
		handle_input_feed(db, input);
		#endif
	}
	free(input);
	dll_free(&db.posts);
	ht_free(&db.likes);
	ht_free(&db.like_count);
	gr_free(&db.user_graph);
	free_users();
	return 0;
}
