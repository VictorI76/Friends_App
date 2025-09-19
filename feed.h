#ifndef FEED_H
#define FEED_H

#include "database.h"
#include "users.h"
#include "doubly_linked_list.h"
#include "utilities.h"
#include "friends.h"
#include "posts.h"

#define COMMON_GROUP_MSG "The closest friend group of %s is:\n"

/**
 * Function that handles the calling of every command from task 3
 *
 * Please add any necessary parameters to the functions
*/
void handle_input_feed(database db, char *input);

/**
 * @brief Prints the first "size" posts from the user friends
 *
 * @param user pointer to the users name
 * @param size the number of how many posts shud be printed
 * @param db the database
 */
void feed(char *user, int size, database db);

/**
 * @brief compare a user id and the user id stored in a post
 *
 * @param id1 the user id
 * @param id2 the user id stored in post
 * @return 1 if the users id are the same, 0 otherwise
 */
int compare_user_id(void *id1, void *id2);

/**
 * @brief Prints all posts and reposts of a user
 *
 * @param user pointer to the user name
 * @param db the database
 */
void profile(char *user, database db);

/**
 * @brief compare a given post id with the post id stored in a post
 *
 * @param id1 given post id
 * @param id2 the post id stored in a post
 * @return 1 if posts id are the same, 0 otherwise
 */
int compare_post_id(void *id1, void *id2);

/**
 * @brief Prints all friends of a user that reposted on his post
 *
 * @param user pointer to the user name
 * @param post_id the post's id
 * @param db the database
 */
void friends_reposts(char *user, int post_id, database db);

/**
 * @brief Frees a doubly linked list representing a clique group
 *
 * @param group the clique group
 */
void feed_free_group(void *group);

/**
 * @brief Checks if a user id can be part of a clique
 *
 * @param graph the user graph
 * @param group the clique group
 * @param possible_friend the id of the clique friend candidate
 * @return 1 if the friend can be inserted in the clique, 0 otherwise
 */
int feed_is_group_friend(gr_graph *graph, dll_list *group,
						 int possible_friend);

/**
 * @brief Checks if two integers are equal
 *
 * @param a a pointer to the address of the first integer
 * @param b a pointer to the address of the second integer
 * @return 1 if the integers are equal, 0 otherwise
 */
int feed_equal_ints(void *a, void *b);

/**
 * @brief Checks if two integers are in sorted order
 *
 * @param a a pointer to the first integer
 * @param b a pointer to the second integer
 * @return 1 if a < b, 0 otherwise
 */
int feed_sort_cond_ints(void *a, void *b);

/**
 * @brief Generates a DEEP copy of a string representing the user id's of a
 *		  clique separated by space
 *
 * @param group the clique group
 * @return a pointer to the HARD copy of the string
 */
char *feed_group_to_string(dll_list *group);

/**
 * @brief Pushes all clique groups in the clique queue that can be generated
 *		  from a previous clique by adding a user and maintaining the
 *		  properties of a clique
 *
 * @param graph the user graph
 * @param q the clique queue
 * @param group initial clique group
 * @param prev_groups the previous cliques hashtable
 */
void feed_push_groups(gr_graph *graph, dll_list *q,
					  dll_list *group, ht_map *prev_groups);

/**
 * @brief Prints a clique group member's username by giving its id
 *
 * @param id_addr a pointer to the id
 */
void feed_common_group_print(void *id_addr);

/**
 * @brief The common group command. It takes a pointer to the command string as
 *		  a parameter and prints the largest clique that has a user
 *
 * @param graph the user graph
 * @param cmd a pointer to the command string
 */
void feed_common_group_command(gr_graph *graph, char *cmd);

#endif // FEED_H
