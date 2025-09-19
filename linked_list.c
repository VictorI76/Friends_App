#include "linked_list.h"

ll_list *ll_create(int data_size, void (*free_func)(void *))
{
	ll_list *list = malloc(sizeof(ll_list));
	DIE(!list, "List allocation failed");
	list->data_size = data_size;
	list->head = NULL;
	list->size = 0;
	list->free_func = free_func;
	return list;
}

ll_node *ll_node_create(ll_list *list, void *data)
{
	ll_node *node = malloc(sizeof(ll_node));
	DIE(!node, "List node allocation failed");
	node->data = malloc(list->data_size);
	DIE(!node->data, "List node data allocation failed");
	memcpy(node->data, data, list->data_size);
	node->next = NULL;
	return node;
}

void ll_node_free(ll_list *list, ll_node **node)
{
	if (!(*node))
		return;
	if (list->free_func)
		list->free_func((*node)->data);
	free(*node);
	*node = NULL;
}

int ll_size(ll_list *list)
{
	return list->size;
}

int ll_is_empty(ll_list *list)
{
	if (!list)
		return 1;
	return !list->size;
}

ll_node *ll_get_nth_node(ll_list *list, int ind)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	ll_node *nav;
	for (nav = list->head; nav->next && ind; nav = nav->next)
		ind--;
	return nav;
}

ll_node *ll_get_prev_node(ll_list *list, ll_node *node)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	for (ll_node *nav = list->head; nav->next; nav = nav->next) {
		if (nav->next == node)
			return nav;
	}
	return NULL;
}

ll_node *ll_insert_after_address(ll_list *list, ll_node *prev, void *data)
{
	list->size++;
	ll_node *new_node = ll_node_create(list, data);
	new_node->next = prev->next;
	prev->next = new_node;
	return new_node;
}

ll_node *ll_insert(ll_list *list, int ind, void *data)
{
	if (!list)
		return NULL;
	if (ind > ll_size(list))
		return NULL;
	if (!ind || !list->head) {
		list->size++;
		ll_node *new_node = ll_node_create(list, data);
		new_node->next = list->head;
		list->head = new_node;
		return new_node;
	}
	return ll_insert_after_address(list, ll_get_nth_node(list, ind - 1), data);
}

ll_node *ll_remove_nth(ll_list *list, int ind)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	if (ind >= ll_size(list))
		return NULL;
	list->size--;
	ll_node *tmp = list->head;
	if (!ind) {
		list->head = tmp->next;
		return tmp;
	}
	ll_node *prev = ll_get_nth_node(list, ind - 1);
	tmp = prev->next;
	prev->next = tmp->next;
	return tmp;
}

ll_node *ll_find_first(ll_list *list, void *data, int (*cond)(void *, void *))
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	for (ll_node *nav = list->head; nav; nav = nav->next) {
		if (cond(nav->data, data))
			return nav;
	}
	return NULL;
}

ll_node *ll_find_last(ll_list *list, void *data, int (*cond)(void *, void *))
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	ll_node *node = NULL;
	for (ll_node *nav = list->head; nav; nav = nav->next) {
		if (cond(nav->data, data))
			node = nav;
	}
	return node;
}

ll_node *ll_remove_by_address(ll_list *list, ll_node *node)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	list->size--;
	if (list->head == node) {
		list->head = node->next;
		return node;
	}
	ll_node *prev = ll_get_prev_node(list, node);
	prev->next = node->next;
	return node;
}

void ll_clear(ll_list *list)
{
	ll_node *tmp;
	while (!ll_is_empty(list)) {
		tmp = ll_remove_nth(list, 0);
		ll_node_free(list, &tmp);
	}
}

void ll_free(ll_list **p_list)
{
	ll_clear(*p_list);
	if (*p_list)
		free(*p_list);
}

void ll_for_each(ll_list *list, void (*func)(void *))
{
	if (!list)
		return;
	if (!func)
		return;
	for (ll_node *nav = list->head; nav; nav = nav->next)
		func(nav->data);
}

void *ll_reduce(ll_list *list, void *acc, void (*func)(void *, void *))
{
	if (!list)
		return acc;
	for (ll_node *nav = list->head; nav; nav = nav->next)
		func(nav->data, acc);
	return acc;
}

int ll_count(ll_list *list, void *data, int (*func)(void *, void *))
{
	if (!list)
		return 0;
	int cnt = 0;
	for (ll_node *nav = list->head; nav; nav = nav->next)
		cnt += !!func(nav->data, data);
	return cnt;
}

ll_node *ll_insert_sorted(ll_list *list, void *data,
						  int (*cond)(void *, void *))
{
	ll_node *prev = ll_find_last(list, data, cond);
	if (!prev)
		return ll_push_front(list, data);
	return ll_insert_after_address(list, prev, data);
}

ll_node *ll_push_front(ll_list *list, void *data)
{
	return ll_insert(list, 0, data);
}

void ll_pop_by_address(ll_list *list, ll_node *node)
{
	ll_node *tmp = ll_remove_by_address(list, node);
	if (!tmp)
		return;
	ll_node_free(list, &tmp);
}
