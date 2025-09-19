#ifndef __UTILITIES_H__
#define __UTILITIES_H__

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include "hash_table.h"

#define DEFAULT_HMAX 1001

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

/**
 * @brief Creates and allocates a DEEP copy of a string
 *
 * @param string a pointer to the string we want to copy
 * @return a pointer to the newly allocated copt of the string
 */
char *str_copy(char *string);

/**
 * @brief Hash function for a string
 *
 * @param a a pointer to the string
 * @return the hashed value of the string
 */
unsigned int hash_function_string(void *a);

/**
 * @brief Hash function for an integer
 *
 * @param a a pointer to the integer
 * @return the hashed value of the integer
 */
unsigned int hash_function_int(void *a);

/**
 * @brief Compares two integers
 *
 * @param a a pointer to the first integer
 * @param b a pointer to the second integer
 * @return -1 if a < b, 1 if a > b and 0 if both are equal
 */
int compare_function_ints(void *a, void *b);

/**
 * @brief Compares two strings
 *
 * @param a a pointer to the first string
 * @param b a pointer to the second string
 * @return -1 if a < b, 1 if a > b and 0 if both are equal
 */
int compare_function_strings(void *a, void *b);

/**
 * @brief Frees a hashtable ht_data in a SHALLOW manner
 *
 * @param elem a pointer to the ht_data
 */
void ht_shallow_free(void *elem);

#endif
