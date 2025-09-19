#ifndef DATABASE_H
#define DATABASE_H

#include "tree.h"
#include "doubly_linked_list.h"
#include "hash_table.h"
#include "graph.h"
#include "utilities.h"
#include "friends.h"
/**
 * @brief Struct representing the database. It contains all posts, all likes
 *		  and how many likes each post has
 *
 */
typedef struct database
{
	//! a doubly linked list containing all posts
	dll_list *posts;
	//! a hashtable containing all likes
	ht_map *likes;
	//! a hashtable containing how many likes each post has
	ht_map *like_count;
    //! a graph containing all users connection
	gr_graph *user_graph;
} database;

#endif /* DATABASE_H */
