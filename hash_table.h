#ifndef __HASH_TABLE_H__
#define __HASH_TABLE_H__

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include "linked_list.h"
#include "doubly_linked_list.h"

/**
 * @brief Struct of a data cell that stores the key & value pairs of a
 *		  hashtable
 *
 */
typedef struct ht_data
{
	void *key;
	void *value;
} ht_data;

/**
 * @brief Struct of a hashtable
 *
 */
typedef struct ht_map
{
	int size, hmax;
	int key_size, value_size;
	ll_list **buckets;
	unsigned int (*hash_func)(void *ptr);
	int (*comp_func)(void *this, void *other);
	void (*free_func)(void *elem);
} ht_map;

/**
 * @brief Creates and allocates a hashtable
 *
 * @param hmax the size of the hashtable array (higher is faster but requires
 *			   more space)
 * @param hash_func a pointer to the function that hashes the keys
 * @param comp_func a pointer to the function that compares the keys
 * @param free_func a function the frees a key & value pair
 * @return a pointer to the newly created hashtable
 */
ht_map *ht_create(int hmax,
				  unsigned int (*hash_func)(void *),
				  int (*comp_func)(void *, void *),
				  void (*free_func)(void *));

/**
 * @brief Checks if the hashtable has a key and returns the address of the
 *		  linked list node that has stores the key & value pair
 *
 * @param ht the hashtable
 * @param key a pointer to the key we want to check for
 * @return the address of the linked list node that has the key & value pair,
 *		   if it exists, or NULL otherwise
 */
ll_node *ht_has_key(ht_map *ht, void *key);

/**
 * @brief Returns a pointer the value associated with a key
 *
 * @param ht the hashtable
 * @param key a pointer to the key we want to get the data from
 * @return a pointer to the value associated with a key, if it exists, or NULL
 *		   otherwise
 */
void *ht_get(ht_map *ht, void *key);

/**
 * @brief Inserts or updates a key & value pair in the hashtable
 *
 * @param ht the hashtable
 * @param key a pointer to the key we want to insert
 * @param key_size the size of the key
 * @param value a pointer to the value we want to insert
 * @param value_size the size of the value
 * @return the address of the linked list node that stores the data
 */
ll_node *ht_put(ht_map *ht, void *key, int key_size, void *value,
				int value_size);

/**
 * @brief Removes a key & value pair from the hashtable
 *
 * @param ht the hashtable
 * @param key a pointer to the key we want to remove
 */
void ht_remove_entry(ht_map *ht, void *key);

/**
 * @brief Returns the number of key & value pairs currently stored in the
 *		  hashtable
 *
 * @param ht the hashtable
 * @return the number of key a& value pairs stored in the hastable as an
 *		   integer
 */
int ht_size(ht_map *ht);

/**
 * @brief Returns the size of the hashtable array
 *
 * @param ht the hashtable
 * @return the size of the hahstable array
 */
int ht_hmax(ht_map *ht);

/**
 * @brief Clears a hashtable and frees the data
 *
 * @param ht the hashtable
 */
void ht_clear(ht_map *ht);

/**
 * @brief Clears and frees the hashtable
 *
 * @param ht the hashtable
 */
void ht_free(ht_map **ht);

/**
 * @brief Applies a function to all of the hashtable key & value pairs
 *
 * @param ht the hashtable
 * @param func a pointer to the function we want to apply
 */
void ht_for_each(ht_map *ht, void (*func)(void *));

/**
 * @brief Applies a function to all of the hashtable key & value pairs also
 *		  considering an accumulator
 *
 * @param ht the hashtable
 * @param acc a pointer to the accumulator
 * @param func the function we want to apply as follows:
 *			   func(node->data, acc)
 * @return a pointer to the accumulator
 */
void *ht_reduce(ht_map *ht, void *acc, void (*func)(void *, void *));

/**
 * @brief Counts the number of values that satisfy a condition, also
 *		  considering data passed as an argument
 *
 * @param ht the hashtable
 * @param data a pointer to the data we want to consider
 * @param func a pointer to a function that is used as follows:
 *			   func(node->data, data)
 * @return the number of values that satisfy a condition as an integer
 */
int ht_count(ht_map *ht, void *data, int (*func)(void *, void *));

/**
 * @brief Returns a doubly linked list containing a SHALLOW copy of the
 *		  key & value pairs that satisfy a condition, taking a pointer to data
 *		  we want to consider
 *
 * @param ht the hashtable data
 * @param data a pointer to the data we want to consider
 * @param func a pointer to the function we want to check, used as follows:
 *			   func(ht_data, data)
 * @return a pointer to the newly allocated doubly linked list containing a
 *		   SHALLOW copy of the key & value pairs
 */
dll_list *ht_get_entries_dll(ht_map *ht, void *data,
							 int (*func)(void *, void *));

#endif /* HASH_TABLE_H */
