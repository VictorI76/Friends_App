#ifndef __TREE_H__
#define __TREE_H__

#include "linked_list.h"

typedef struct tr_node tr_node;

/**
 * @brief Struct representing the node of a generic tree
 *
 */
typedef struct tr_node
{
	//! the data of a tree node
	void *data;
	//! a pointer to the parent node
	tr_node *parent;
	//! a linked list representing the children of the node
	ll_list *children;
} tr_node;

/**
 * @brief Struct representing a generic tree
 *
 */
typedef struct tr_tree
{
	//! tree's data size
	int data_size;
	//! a pointer to the root node
	tr_node *root;
	//! function that frees the data inside a tree node
	void (*free_func)(void *elem);
	//! function for sorting the children of a node
	int (*sort_func)(void *this, void *other);
} tr_tree;

/**
 * @brief Creates and allocates a tree
 *
 * @param data_size data size of the tree
 * @param free_func a pointer to a function that frees a tree node's data
 * @param sort_func a pointer to a function that determines if two nodes are
 *					ordered. Ex: func(10, 20) = 1, func(20, 10) = 0
 * @return a pointer to the newly created tree
 */
tr_tree *tr_tree_create(int data_size, void (*free_func)(void *),
						int (*sort_func)(void *, void *));

/**
 * @brief Creates and allocates a tree node
 *
 * @param tree the tree
 * @param parent a pointer to the parent of the node
 * @param data a pointer to the data we want to store inside the node
 * @return a pointer to the newly created tree node
 */
tr_node *tr_node_create(tr_tree *tree, tr_node *parent, void *data);

/**
 * @brief Frees a tree node
 *
 * @param free_func a pointer to the free function for a tree node
 * @param node a pointer to the address of the node we want to free
 */
void tr_node_free(void (*free_func)(void *), tr_node **node);

/**
 * @brief Finds the left-most tree node that satisfies a condition. The
 *		  function is recursive
 *
 * @param node a pointer to a node. Checks is the node is the one that
 *			   satisfies the condition and recursively checks all of its
 *			   descendents
 * @param data a pointer of the data we want to consider
 * @param cond_func a pointer to a function that checks if two tree node's data
 *					are equal
 * @return a pointer to the tree node we want to search for or NULL if it
 *		   doesn't exist
 */
tr_node *__tr_find_first(tr_node *node, void *data,
						 int (*cond_func)(void *, void *));

/**
 * @brief Finds the left-most tree node from the root that satisfies a
 *		  condition.
 *
 * @param tree the tree
 * @param data a pointer to the data we want to consider
 * @param cond_func a pointer to a function that represents the condition
 * @return a pointer to the tree node we want to search for or NULL if it
 *		   doesn't exist
 */
tr_node *tr_find_first(tr_tree *tree, void *data,
					   int (*cond_func)(void *, void *));

/**
 * @brief Inserts a child inside a parent's children list with the given data
 *
 * @param tree the tree
 * @param parent a pointer the parent node
 * @param data a pointer to the data we want to insert
 * @return a pointer to the linked list node that contains the newly created
 *		   node
 */
ll_node *tr_insert_child(tr_tree *tree, tr_node *parent, void *data);

/**
 * @brief Inserts a node in a tree using the parent's data
 *
 * @param tree the tree
 * @param parent_data a pointer to the parent data
 * @param data a pointer to the data we want to insert
 * @param equal_func a pointer to the function that checks if two tree node's
 *					 data are equal
 * @return returns a pointer to the linked list node that contains the newly
 *		   created node
 */
ll_node *tr_insert(tr_tree *tree, void *parent_data, void *data,
				   int (*equal_func)(void *, void *));

/**
 * @brief Removes a child from a parent's list. It also removes the descendents
 *		  of the deleted node
 *
 * @param parent a pointer to the parent node
 * @param data a pointer to the data of the node we want to remove
 * @param equal_func a pointer to a function that checks if two node's data are
 *					 equal
 */
void tr_remove_child(tr_tree *tree, tr_node *parent, void *data,
					 int (*equal_func)(void *, void *));

/**
 * @brief Searches for a node and deletes it and it's descendents
 *
 * @param tree the tree
 * @param data a pointer to the data of the node we want to remove
 * @param equal_func a function that checks if two node's data are equal
 * @return 1 if the node exists, otherwise 0
 */
int tr_remove(tr_tree *tree, void *data, int (*equal_func)(void *, void *));

/**
 * @brief Removes the node and all of its descendents. It doesn't remove the
 *		  node from the parent's children list
 *
 * @param tree the tree
 * @param node a pointer to the node that we want to remove the branch of
 */
void tr_remove_branch(tr_tree *tree, tr_node **node);

/**
 * @brief Recursive function that applies a function to the node and all of its
 *		  descendents, considering a given data
 *
 * @param node a pointer to the node that starts the branch we want to apply
 *			   the function to
 * @param data a pointer to the data we want to consider
 * @param func a pointer to the function we want to apply
 */
void __tr_for_each(tr_node *node, void *data, void (*func)(void *, void *));

/**
 * @brief Applies a function to all nodes inside the tree, considering a
 *		  given data
 *
 * @param node a pointer to the node that starts the branch we want to apply
 *			   the function to
 * @param data a pointer to the data we want to consider
 * @param func a pointer to the function we want to apply
 */
void tr_for_each(tr_tree *tree, void *data, void (*func)(void *, void *));

/**
 * @brief Frees a tree
 *
 * @param p_tree the address of the tree
 */
void tr_free(tr_tree **p_tree);

/**
 * @brief Applies a function to each ascendent of a tree node, considering a
 *		  pointer to data. Can be also used as a reduce
 *
 * @param node a pointer to the node
 * @param data a pointer to the data
 * @param func a pointer to the function we want to apply
 */
void tr_for_each_parent(tr_node *node, void *data,
						void (*func)(void *, void *));

#endif /* __TREE_H__ */
