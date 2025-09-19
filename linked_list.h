#ifndef __LINKED_LIST_H__
#define __LINKED_LIST_H__

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>

#ifndef __DIE__
#define __DIE__
#define DIE(assertion, call_description)				\
	do {								\
		if (assertion) {					\
			fprintf(stderr, "(%s, %d): ",			\
							__FILE__, __LINE__);		\
			perror(call_description);			\
			exit(errno);					\
		}							\
	} while (0)
#endif

typedef struct ll_node ll_node;

/**
 * @brief Struct representing a node of a linked list
 *
 */
typedef struct ll_node
{
	//! a pointer to the data we want to store
	void *data;
	//! a pointer to the next node of the linked list
	ll_node *next;
} ll_node;

/**
 * @brief Struct representing a linked list
 *
 */
typedef struct ll_list
{
	//! the size of the linked list
	int size;
	//! the size of the data stored in the linked list
	int data_size;
	//! the function called to free the data of a node
	void (*free_func)(void *elem);
	//! head of the linked list
	ll_node *head;
} ll_list;

/**
 * @brief Creates and allocates a linked list
 *
 * @param data_size the data size of the elements contained by the doubly
 *					linked list
 * @param free_func the function pointer to a function that frees the
 *					elements of the linked list
 * @return a pointer to the newly created linked list
 */
ll_list *ll_create(int data_size, void (*free_func)(void *));

/**
 * @brief Creates and allocates a linked list node
 *
 * @param list the linked list where the node will be created
 * @param data a void pointer to the data that will be stored inside the node
 * @return a pointer to the newly created linked list node
 */
ll_node *ll_node_create(ll_list *list, void *data);

/**
 * @brief Deletes the linked list node and the data within it
 *
 * @param list the list where the linked list node is stored
 * @param node the node that we want to free
 */
void ll_node_free(ll_list *list, ll_node **node);

/**
 * @brief Returns the size of the linked list
 *
 * @param list the linked list
 * @return the size of the linked list as an integer
 */
int ll_size(ll_list *list);

/**
 * @brief Checks id the linked list is empty
 *
 * @param list the linked list
 * @return 1 if the list is empty and 0 otherwise
 */
int ll_is_empty(ll_list *list);

/**
 * @brief Returns the address of the nth node of a noubly linked list
 *
 * @param list the linked list
 * @param ind the index of the node address we want
 * @return a pointer to the linked list node of index ind
 */
ll_node *ll_get_nth_node(ll_list *list, int ind);

/**
 * @brief Returns the address of a linked list node that is previous to
 *		  another node
 *
 * @param list the linked list
 * @param node a pointer to the linked list node we want to get the address
 *			   of the node situated previusly of
 * @return a pointer to the linked list node situated previously to the node
 *		   passed as argument
 */
ll_node *ll_get_prev_node(ll_list *list, ll_node *node);

/**
 * @brief inserts data after a linked list node
 *
 * @param list the linked list
 * @param prev the address of the node that we want to insert after
 * @param data the data we want to insert
 * @return the pointer to the linked list node created of index ind
 */
ll_node *ll_insert_after_address(ll_list *list, ll_node *prev, void *data);

/**
 * @brief inserts data on the nth position of a list
 *
 *
 * @param list the linked list
 * @param ind the index where we want to insert the data
 * @param data the data we want to insert
 * @return the pointer to the linked list node created of index ind
 */
ll_node *ll_insert(ll_list *list, int ind, void *data);

/**
 * @brief Removes the nth node of the list without freeing the node and data
 *
 * @param list the linked list
 * @param ind the index of the node we want to remove
 * @return the pointer of the removed node or NULL
 */
ll_node *ll_remove_nth(ll_list *list, int ind);

/**
 * @brief Finds the first node that satisfies a condition
 *
 * @param list the linked list
 * @param data the data that is considered while checking the condition
 *			   as follows: cond(node->data, data)
 * @param cond a pointer to the function that represents the condition
 * @return a pointer to the first linked list node that satisfies the
 *		   condition
 */
ll_node *ll_find_first(ll_list *list, void *data, int (*cond)(void *, void *));

/**
 * @brief Removes a linked list node from the list using its address
 *		  without freeing the node or the data
 *
 * @param list the linked list
 * @param node the address of the linked list node we want to remove
 * @return a pointer to the linked list node that is removed
 */
ll_node *ll_remove_by_address(ll_list *list, ll_node *node);

/**
 * @brief Clears the linked list and frees all the nodes and data
 *
 * @param list the linked list
 */
void ll_clear(ll_list *list);

/**
 * @brief Clears and frees the linked list
 *
 * @param p_list the linked list
 */
void ll_free(ll_list **p_list);

/**
 * @brief Applies a function to all the linked list data
 *
 * @param list the linked list
 * @param func a pointer to the function we want to apply
 */
void ll_for_each(ll_list *list, void (*func)(void *));

/**
 * @brief Applies a function on the linked list data while considering
 *		  an accumulator
 *
 * @param list the linked list
 * @param acc a pointer to the accumulator
 * @param func the function that is applied as follows:
 *			   func(node->data, acc)
 * @return a pointer to the accumulator
 */
void *ll_reduce(ll_list *list, void *acc, void (*func)(void *, void *));

/**
 * @brief Counts the number of values that satisfy a condition, also
 *		  considering data passed as an argument
 *
 * @param list the linked list
 * @param data a pointer to the data we want to consider
 * @param func a pointer to a function that is used as follows:
 *			   func(node->data, data)
 * @return the number of values that satisfy a condition as an integer
 */
int ll_count(ll_list *list, void *data, int (*func)(void *, void *));

/**
 * @brief Inserts data in a linked list in a way that keeps the list sorted
 *
 * @param list the linked list
 * @param data the data we want to insert
 * @param cond a pointer to a function that returns 1 if the first param and
 *			   second param (in this order) would be sorted and 0 otherwise.
 *			   Ex: cond(10, 20) = 1, cond(20, 10) = 0
 * @return the pointer to the linked list node created of index ind
 */
ll_node *ll_insert_sorted(ll_list *list, void *data,
						  int (*cond)(void *, void *));

/**
 * @brief Finds the last node that satisfies a condition
 *
 * @param list the linked list
 * @param data the data that is considered while checking the condition
 *			   as follows: cond(node->data, data)
 * @param cond a pointer to the function that represents the condition
 * @return a pointer to the first linked list node that satisfies the condition
 */
ll_node *ll_find_last(ll_list *list, void *data, int (*cond)(void *, void *));

/**
 * @brief Pushes data to the front of the linked list
 *
 * @param list the linked list
 * @param data a pointer to the data we want to insert
 * @return the address of the newly created node
 */
ll_node *ll_push_front(ll_list *list, void *data);

/**
 * @brief Removes and frees the node and data of a node address
 *
 * @param list the linked list
 * @param node the address of the linked list node we want to pop
 */
void ll_pop_by_address(ll_list *list, ll_node *node);

#endif /* LINKED_LIST_H */
