#include "graph.h"

gr_graph *gr_create(int max_nodes, int oriented, int sorted)
{
	gr_graph *graph = malloc(sizeof(gr_graph));
	DIE(!graph, "Graph allocation failed");
	graph->max_nodes = max_nodes;
	graph->nodes = calloc(max_nodes, sizeof(ll_list *));
	DIE(!graph->nodes, "Graph node array allocation failed");
	graph->oriented = oriented;
	graph->sorted = sorted;
	return graph;
}

int gr_int_sort_cond(void *a, void *b)
{
	int int_a = *(int *)a;
	int int_b = *(int *)b;
	return int_a < int_b;
}

int gr_int_equal_cond(void *a, void *b)
{
	int int_a = *(int *)a;
	int int_b = *(int *)b;
	return int_a == int_b;
}

void gr_add_connection(gr_graph *graph, int x, int y)
{
	if (gr_exists(graph, x, y))
		return;
	if (!graph->nodes[x])
		graph->nodes[x] = ll_create(sizeof(int), free);
	ll_list *list = graph->nodes[x];
	if (!graph->sorted) {
		ll_push_front(list, &y);
		return;
	}
	ll_insert_sorted(list, &y, gr_int_sort_cond);
}

void gr_push(gr_graph *graph, int x, int y)
{
	if (!graph)
		return;
	gr_add_connection(graph, x, y);
	if (!graph->oriented)
		gr_add_connection(graph, y, x);
}

ll_node *gr_exists(gr_graph *graph, int x, int y)
{
	return ll_find_first(graph->nodes[x], &y, gr_int_equal_cond);
}

int gr_remove_connection(gr_graph *graph, int x, int y)
{
	ll_list *list = graph->nodes[x];
	ll_node *node = gr_exists(graph, x, y);
	if (!node)
		return 0;
	ll_pop_by_address(list, node);
	return 1;
}

int gr_pop(gr_graph *graph, int x, int y)
{
	if (!graph)
		return 0;
	int removed = gr_remove_connection(graph, x, y);
	if (!graph->oriented)
		removed &= gr_remove_connection(graph, y, x);
	return removed;
}

void gr_clear(gr_graph *graph)
{
	for (int i = 0; i < graph->max_nodes; i++)
		ll_free(graph->nodes + i);
}

void gr_free(gr_graph **graph)
{
	gr_clear(*graph);
	free((*graph)->nodes);
	free(*graph);
}

void gr_print_int(void *elem)
{
	printf("%d ", *(int *)elem);
}

void gr_print(gr_graph *graph)
{
	for (int i = 0; i < graph->max_nodes; i++) {
		ll_list *list = graph->nodes[i];
		if (!list)
			continue;
		if (ll_is_empty(list))
			continue;
		printf("%d: ", i);
		ll_for_each(list, gr_print_int);
		printf("\n");
	}
}
