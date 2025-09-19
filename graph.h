#ifndef __GRAPH_H__
#define __GRAPH_H__

#include "linked_list.h"

#define GR_SORTED 1
#define GR_NOT_SORTED 0
#define GR_ORIENTED 1
#define GR_UNORIENTED 0

/**
 * @brief Struct representing a simple graph. It can add, remove or check if
 *		  two nodes are connected
 *
 */
typedef struct gr_graph
{
	//! an array of linked lists that stores ints representing connections
	//! between nodes
	ll_list **nodes;
	//! if the nodes of the graph should be sorted or not
	int sorted;
	//! the maximum id of a node
	int max_nodes;
	//! if the graph is oriented or unoriented
	int oriented;
} gr_graph;

/**
 * @brief Creates and allocates a simple graph
 *
 * @param max_nodes the maximum id of a node
 * @param oriented 0 if the graph should be unoriented, oriented otherwise
 * @param sorted 0 if the graph nodes shouldn't be sorted, sorted otherwise
 * @return an address to the newly created and allocated graph
 */
gr_graph *gr_create(int max_nodes, int oriented, int sorted);

/**
 * @brief Adds a connection between two nodes in a simple graph
 *
 * @param graph the simple graph
 * @param x the id of the source node
 * @param y the id of the destination node
 */
void gr_add_connection(gr_graph *graph, int x, int y);

/**
 * @brief Removes a connection between two nodes in a simple graph
 *
 * @param graph the simple graph
 * @param x the id of the source node
 * @param y the id of the destination node
 * @return 1 if the connection exists, 0 otherwise
 */
int gr_remove_connection(gr_graph *graph, int x, int y);

/**
 * @brief Pushes a connection between two nodes in a simple graph
 *
 * @param graph the simple graph
 * @param x the id of the source node
 * @param y the id of the destination node
 */
void gr_push(gr_graph *graph, int x, int y);

/**
 * @brief Checks if two nodes have a connection
 *
 * @param graph the simple graph
 * @param x the id of the source node
 * @param y the id of the destination node
 * @return a address to the linked list node where the connection is stored,
 *		   NULL if the connection doesn't exist
 */
ll_node *gr_exists(gr_graph *graph, int x, int y);

/**
 * @brief Pops a connection in a simple graph
 *
 * @param graph the simple graph
 * @param x the id of the source node
 * @param y the id of the destination node
 * @return 1 if the connection existed before popping, 0 otherwise
 */
int gr_pop(gr_graph *graph, int x, int y);

/**
 * @brief Removes and frees all connections within a graph
 *
 * @param graph the simple graph
 */
void gr_clear(gr_graph *graph);

/**
 * @brief Clears and frees a simple graph
 *
 * @param graph the simple graph
 */
void gr_free(gr_graph **graph);

/**
 * @brief Prints all the connections within a simple graph
 *
 * @param graph the simple graph
 */
void gr_print(gr_graph *graph);

#endif /* __GRAPH_H__*/
