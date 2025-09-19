#ifndef __DOUBLY_LINKEDLIST_H__
#define __DOUBLY_LINKEDLIST_H__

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

typedef struct dll_node dll_node;

/**
 * @brief Struct representing a node of a doubly linked list
 *
 */
typedef struct dll_node
{
	//! pointer to the data we want to store
	void *data;
	//! the next nodes address
	dll_node *next;
	//! the previous node address
	dll_node *prev;
} dll_node;

/**
 * @brief Struct representing a doubly linked list
 *
 */
typedef struct dll_list
{
	//! the size of the data we want to store on the list
	int data_size;
	//! the size of the list
	int size;
	//! the function that is called to free data from a node
	void (*free_func)(void *elem);
	//! head and tail pointers of the doubly linked list
	dll_node *head, *tail;
} dll_list;

/**
 * @brief Creates and allocates a doubly linked list
 *
 * @param data_size the data size of the elements contained by the doubly
 *					linked list
 * @param free_func the function pointer to a function that frees the
 *					elements of the doubly linked list
 * @return a pointer to the newly created doubly linked list
 */
dll_list *dll_create(int data_size, void (*free_func)(void *));

/**
 * @brief Creates and allocates a doubly linked list node
 *
 * @param list the doubly linked list where the node will be created
 * @param data a void pointer to the data that will be stored inside the node
 * @return a pointer to the newly created doubly linked list node
 */
dll_node *dll_node_create(dll_list *list, void *data);

/**
 * @brief Deletes the doubly linked list node and the data within it
 *
 * @param list the list where the doubly linked list node is stored
 * @param node the node that we want to free
 */
void dll_node_free(dll_list *list, dll_node **node);

/**
 * @brief Returns the size of the doubly linked list
 *
 * @param list the doubly linked list
 * @return the size of the doubly linked list as an integer
 */
int dll_size(dll_list *list);

/**
 * @brief Checks id the doubly linked list is empty
 *
 * @param list the doubly linked list
 * @return 1 if the list is empty and 0 otherwise
 */
int dll_is_empty(dll_list *list);

/**
 * @brief Returns the address of the nth node of a noubly linked list
 *
 * @param list the doubly linked list
 * @param ind the index of the node address we want
 * @return a pointer to the doubly linked list node of index ind
 */
dll_node *dll_get_nth_node(dll_list *list, int ind);

/**
 * @brief inserts data on the nth position of a list
 *
 *
 * @param list the doubly linked list
 * @param ind the index where we want to insert the data
 * @param data the data we want to insert
 * @return the pointer to the doubly linked list node created of index ind
 */
dll_node *dll_insert(dll_list *list, int ind, void *data);

/**
 * @brief inserts data after a doubly linked list node
 *
 * @param list the doubly linked list
 * @param prev the address of the node that we want to insert after
 * @param data the data we want to insert
 * @return the pointer to the doubly linked list node created of index ind
 */
dll_node *dll_insert_after_address(dll_list *list, dll_node *prev, void *data);

/**
 * @brief inserts data in a doubly linked list in a way that keeps the list
 *		  sorted
 *
 * @param list the doubly linked list
 * @param data the data we want to insert
 * @param cond a pointer to a function that returns 1 if the first param and
 *			   second param (in this order) would be sorted and 0 otherwise.
 *			   Ex: cond(10, 20) = 1, cond(20, 10) = 0
 * @return the pointer to the doubly linked list node created of index ind
 */
dll_node *dll_insert_sorted(dll_list *list, void *data,
							int (*cond)(void *, void *));

/**
 * @brief Removes the nth node of the list without freeing the node and data
 *
 * @param list the doubly linked list
 * @param ind the index of the node we want to remove
 * @return the pointer of the removed node or NULL
 */
dll_node *dll_remove_nth(dll_list *list, int ind);

/**
 * @brief Finds the first node that satisfies a condition
 *
 * @param list the doubly linked list
 * @param data the data that is considered while checking the condition
 *			   as follows: cond(node->data, data)
 * @param cond a pointer to the function that represents the condition
 * @return a pointer to the first doubly linked list node that satisfies the
 *		   condition
 */
dll_node *dll_find_first(dll_list *list, void *data,
						 int (*cond)(void *, void *));

/**
 * @brief Removes a doubly linked list node from the list using its address
 *		  without freeing the node or the data
 *
 * @param list the doubly linked list
 * @param node the address of the doubly linked list node we want to remove
 * @return a pointer to the doubly linked list node that is removed
 */
dll_node *dll_remove_by_address(dll_list *list, dll_node *node);

/**
 * @brief Clears the doubly linked list and frees all the nodes and data
 *
 * @param list the doubly linked list
 */
void dll_clear(dll_list *list);

/**
 * @brief Clears and frees the doubly linked list
 *
 * @param p_list the doubly linked list
 */
void dll_free(dll_list **p_list);

/**
 * @brief Applies a function to all the doubly linked list data
 *
 * @param list the doubly linked list
 * @param func a pointer to the function we want to apply
 */
void dll_for_each(dll_list *list, void (*func)(void *));

/**
 * @brief Applies a function on the doubly linked list data while considering
 *		  an accumulator
 *
 * @param list the doubly linked list
 * @param acc a pointer to the accumulator
 * @param func the function that is applied as follows:
 *			   func(node->data, acc)
 * @return a pointer to the accumulator
 */
void *dll_reduce(dll_list *list, void *acc, void (*func)(void *, void *));

/**
 * @brief Pushes data to the front of the doubly linked list
 *
 * @param list the doubly linked list
 * @param data a pointer to the data we want to insert
 * @return the address of the newly created node
 */
dll_node *dll_push_front(dll_list *list, void *data);

/**
 * @brief Pushes data to the back of a doubly linked list
 *
 * @param list the doubly linked list
 * @param data a pointer to the data
 * @return a pointer to the newly created node
 */
dll_node *dll_push_back(dll_list *list, void *data);

/**
 * @brief Returns the data at the front of the doubly linked list
 *
 * @param list the doubly linked list
 * @return a pointer to the data
 */
void *dll_front(dll_list *list);

/**
 * @brief Returns the data at the back of a doubly linked list
 *
 * @param list the doubly linked list
 * @return a pointer to the data
 */
void *dll_back(dll_list *list);

/**
 * @brief Removes and frees the node and data at the front of the doubly
 *		  linked list
 *
 * @param list the doubly linked list
 */
void dll_pop_front(dll_list *list);

/**
 * @brief Removes and frees the node and data at the front of the doubly
 *		  linked list
 *
 * @param list the doubly linked list
 */
void dll_pop_back(dll_list *list);

/**
 * @brief Removes and frees the node and data of a node address
 *
 * @param list the doubly linked list
 * @param node the address of the doubly linked list node we want to pop
 */
void dll_pop_by_address(dll_list *list, dll_node *node);

/**
 * @brief Inserts a doubly linked list node after an address
 *
 * @param list the doubly linked list
 * @param prev the address of the node we want to insert after
 * @param node the address of the node we want to insert
 * @return the address of the inserted node
 */
dll_node *dll_insert_node_after_address(dll_list *list, dll_node *prev,
										dll_node *node);

/**
 * @brief Inserts a doubly linked list node on the nth position
 *
 * @param list the doubly linked list
 * @param ind the index where we want to place the node
 * @param node the doubly linked list node we want to insert
 * @return the address of the inserted doubly linked list node
 */
dll_node *dll_insert_node(dll_list *list, int ind, dll_node *node);

/**
 * @brief Pushes a doubly linked list node to the front of the list
 *
 * @param list the doubly linked list
 * @param node the address of the node we want to insert
 * @return the address of the inserted doubly linked list node
 */
dll_node *dll_push_front_node(dll_list *list, dll_node *node);

/**
 * @brief Pushes a doubly linked list node to the back of the list
 *
 * @param list the doubly linked list
 * @param node the address of the doubly linked list node we want to insert
 * @return the address of the inserted doubly linked list node
 */
dll_node *dll_push_back_node(dll_list *list, dll_node *node);

/**
 * @brief Returns the number of elements that satisfy a condition
 *
 * @param list the doubly linked list
 * @param func a pointer to the function that represents a condition
 * @return the number of elements that satisfy the condition as an integer
 */
int dll_count(dll_list *list, int (*func)(void *));

/**
 * @brief Pushes back and element from "data" in a list
 *
 * @param data a pointer to the data
 * @param new_list a pointer to the list
 */
void dll_copy_func(void *data, void *new_list);

/**
 * @brief Creates and allocates a DEEP copy of a doubly linked list
 *
 * @param list the doubly linked list we want to copy
 * @return a pointer to the newly created doubly linked list
 */
dll_list *dll_copy(dll_list *list);

#endif /* DOUBLY_LINKED_LIST_H */
