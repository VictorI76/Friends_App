#ifndef FRIENDS_H
#define FRIENDS_H

#include "users.h"
#include "graph.h"
#include "doubly_linked_list.h"

#define MAX_COMMAND_LEN 400
#define MAX_PEOPLE 550

/**
 * Function that handles the calling of every command from task 1
 *
 * Please add any necessary parameters to the functions
*/
void handle_input_friends(char *input, gr_graph *user_graph);

/**
 * @brief Adds a conection between two users
 *
 * @param user1 pointer to the first user name
 * @param user2 pointer to the second user name
 * @param user_graph the users relation graph
 */
void add_user(char *user1, char *user2, gr_graph *user_graph);

/**
 * @brief Remove a conection between two users
 *
 * @param user1 pointer to the first user name
 * @param user2 pointer to the second user name
 * @param user_graph the users relation graph
 */
void remove_user(char *user1, char *user2, gr_graph *user_graph);

/**
 * @brief Prints the friends of the friends of the user
 *
 * @param user1 pointer to the user name
 * @param user_graph the users relation graph
 */
void friends_suggestions(char *user1, gr_graph *user_graph);

/**
 * @brief Prints the number of friends of the user1
 *
 * @param user1 pointer to the user name
 * @param user_graph the users relation graph
 */
void friends_number(char *user1, gr_graph *user_graph);

/**
 * @brief Prints the most popular person between user1 and his friends
 *
 * @param user1 pointer to the user name
 * @param user_graph the users relation graph
 */
void most_popular(char *user1, gr_graph *user_graph);

/**
 * @brief Prints the friends between user1 and user2
 *
 * @param user1 pointer to the first user name
 * @param user2 pointer to the second user name
 * @param user_graph the users relation graph
 */
void common_friends(char *user1, char *user2, gr_graph *user_graph);

/**
 * @brief Prints the distance between two users if they are connectied
 *
 * @param user1 pointer to the first user name
 * @param user2 pointer to the second user name
 * @param user_graph the users relation graph
 */
void friends_distance(char *user1, char *user2, gr_graph *user_graph);

#endif // FRIENDS_H
