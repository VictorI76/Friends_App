#ifndef POSTS_H
#define POSTS_H

#include "tree.h"
#include "doubly_linked_list.h"
#include "hash_table.h"
#include "database.h"

#define POST_CREATE_MSG "Created %s for %s\n"
#define POST_REPOST_MSG "Created repost #%d for %s\n"
#define POST_GET_POST "%s - Post by %s\n"
#define POST_GET_REPOST "Repost #%d by %s\n"
#define POST_COMMON_MSG "The first common repost of %d and %d is %d\n"
#define POST_LIKE_POST "User %s %s post %s\n"
#define POST_LIKE_REPOST "User %s %s repost %s\n"
#define POST_GET_LIKES_POST "Post %s has %d likes\n"
#define POST_GET_LIKES_REPOST "Repost #%d has %d likes\n"
#define POST_RATIO_ORIGINAL "The original post is the highest rated\n"
#define POST_RATIO_REPOST "Post %d got ratio'd by repost %d\n"
#define POST_DELETE_POST "Deleted %s\n"
#define POST_DELETE_REPOST "Deleted repost #%d of post %s\n"

/**
 * @brief Struct representing a post
 *
 */
typedef struct post
{
	//! the post's id
	int id;
	//! the post's title
	char *title;
	//! the id of the user that made the post
	int user_id;
	//! a generic tree holding reposts
	tr_tree *events;
} post;

/**
 * Function that handles the calling of every command from task 2
 *
 * Please add any necessary parameters to the functions
*/
void handle_input_posts(database db, char *input);

/**
 * @brief Creates and allocates a post. The post's id is incremented
 *		  automatically, starting from 1
 *
 * @param title a pointer to the post's title
 * @param user_id the id of the user that made the post
 * @return a pointer to the newly created post
 */
post *post_create(char *title, int user_id);

/**
 * @brief Frees a post given the post address
 *
 * @param post_addr a pointer to the post address
 */
void post_free(void *post_addr);

/**
 * @brief Condition for sorting posts ascending by the post id
 *
 * @param post_a_ptr a pointer to the first post
 * @param post_b_ptr a pointer to the second post
 * @return 1 if posts are put in the right order, 0 otherwise
 */
int post_sort_func(void *post_a_ptr, void *post_b_ptr);

/**
 * @brief Checks if a post has a certain id
 *
 * @param this a pointer to the post
 * @param id a pointer to the address of an integer representing the id
 * @return 1 if the id matches, 0 otherwise
 */
int post_equals_id(void *this, void *id);

/**
 * @brief Returns a dummy post used as root repost for the events of a post
 *
 * @return the dummy post
 */
post post_root_repost(void);

/**
 * @brief Creates and allocates a post
 *
 * @param title a pointer to the title of the post
 * @param user_id the user id
 * @return a pointer to the newly allocated post
 */
post *post_create(char *title, int user_id);

/**
 * @brief Creates and pushes a post to the posts list
 *
 * @param posts the posts list
 * @param title a pointer to the title
 * @param user_id the user id
 * @return a pointer to the doubly linked list node that contains the post
 */
dll_node *post_push(dll_list *posts, char *title, int user_id);

/**
 * @brief Pushes a node in the posts list by giving a command
 *
 * @param posts the posts list
 * @param cmd a pointer to the command string
 */
void posts_create_command(dll_list *posts, char *cmd);

/**
 * @brief Pushes a repost inside the events tree of a post
 *
 * @param posts the posts list
 * @param user_id the user's id
 * @param post_id the post's id
 * @param repost_id the repost's id
 * @return a pointer to the linked list node
 */
ll_node *post_push_repost(dll_list *posts, int user_id,
						  int post_id, int repost_id);

/**
 * @brief Pushes a repost inside the events tree of a post by giving a command
 *
 * @param posts the posts list
 * @param cmd a pointer to the command string
 */
void posts_repost_command(dll_list *posts, char *cmd);

/**
 * @brief Creates a doubly linked list containing all of the post that are
 *		  ascendents of a tree node
 *
 * @param repost_adr a pointer to the repost inside the post's tree
 * @param list_adr the address of the list we want to create
 */
void post_trace_ids(void *repost_adr, void *list_adr);

/**
 * @brief Prints the common repost of two reposts by giving a command string
 *
 * @param posts the posts list
 * @param cmd a pointer to the command string
 */
void posts_common_repost_command(dll_list *posts, char *cmd);

/**
 * @brief Prints a repost. The second parameter is ignored
 *
 * @param this the repost
 * @param other ignored
 */
void post_print_reposts(void *this, void *other);

/**
 * @brief Prints all reposts of a post by giving a command string
 *
 * @param posts the posts list
 * @param cmd a pointer to the command string
 */
void posts_get_reposts_command(dll_list *posts, char *cmd);

/**
 * @brief Creates and allocates the like string by appending the post id to the
 *		  user id. The like id is formed like "<user_id post_id>". Ex: "12 32"
 *
 * @param user_id the user id
 * @param post_id the post id
 * @return a pointer to the like key
 */
char *post_gen_like_key(int user_id, int post_id);

/**
 * @brief Toggles a like. It is stored or removed from the likes hashtable.
 *
 * @param db the database
 * @param user_id the user id
 * @param post_id the post id
 * @param repost_id the repost id
 * @return 1 if the post was liked, 0 if it was unliked
 */
int post_like(database db, int user_id, int post_id, int repost_id);

/**
 * @brief Toggles a like by giving a command string
 *
 * @param db the database
 * @param cmd a pointer to the command string
 */
void posts_like_command(database db, char *cmd);

/**
 * @brief Returns the number of likes a post has
 *
 * @param like_count the like count hashtable
 * @param post_id the post id
 * @return an integer representing the number of likes a post has
 */
int post_get_likes(ht_map *like_count, int post_id);

/**
 * @brief Prints the number of likes a post has by giving a command string
 *
 * @param db the database
 * @param cmd a pointer to the command string
 */
void posts_get_likes_command(database db, char *cmd);

/**
 * @brief Modifies the "other" parameter such that the integer part stores
 *		  the repost with the most likes. It is recommended to set the integer
 *		  part of the "other" parameter the post id. The "other" parameter is
 *		  structured as follows: first sizeof(ht_map *) bytes is the address to
 *		  the like count hashtable and the next sizeof(int) bytes are the post
 *		  with the most likes (the post id initially)
 *
 * @param this a pointer to the repost
 * @param other a pointer to the address with the bytes mentioned before
 */
void post_max_likes(void *this, void *other);

/**
 * @brief Prints the repost with the most likes if a repost has more likes than
 *		  the original post, or the post if it has the most likes. It gets a
 *		  command string as argument.
 *
 * @param db the database
 * @param cmd a pointer to the command string
 */
void posts_ratio_command(database db, char *cmd);

/**
 * @brief Deletes a post from the posts list and all of its reposts, or deletes
 *		  a repost and all of the children reposts if the repost argument is
 *		  specified. It has a pointer to the command string as parameter
 *
 * @param db the database
 * @param cmd a pointer to the command string
 */
void posts_delete_command(database db, char *cmd);

#endif /* POSTS_H */
