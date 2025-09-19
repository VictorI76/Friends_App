#include "doubly_linked_list.h"

dll_list *dll_create(int data_size, void (*free_func)(void *))
{
	dll_list *list = malloc(sizeof(dll_list));
	DIE(!list, "List allocation failed");
	list->data_size = data_size;
	list->free_func = free_func;
	list->head = NULL;
	list->tail = NULL;
	list->size = 0;
	return list;
}

dll_node *dll_node_create(dll_list *list, void *data)
{
	dll_node *node = malloc(sizeof(dll_node));
	DIE(!node, "List node allocation failed");
	node->data = malloc(list->data_size);
	DIE(!node->data, "List node data allocation failed");
	memcpy(node->data, data, list->data_size);
	node->next = NULL;
	node->prev = NULL;
	return node;
}

void dll_node_free(dll_list *list, dll_node **node)
{
	if (list->free_func) {
		list->free_func((*node)->data);
		(*node)->data = NULL;
	}
	free(*node);
	*node = NULL;
}

int dll_size(dll_list *list)
{
	return list->size;
}

int dll_is_empty(dll_list *list)
{
	if (!list)
		return 1;
	return !list->head;
}

dll_node *dll_get_nth_node(dll_list *list, int ind)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	if (ind >= dll_size(list))
		return list->tail;
	int dir = 2  * ind <= dll_size(list);
	dll_node *nav = dir ? list->head : list->tail;
	for (int i = !dir * (dll_size(list) - 1); i != ind; i += 2 * dir - 1)
		nav = dir ? nav->next : nav->prev;
	return nav;
}

dll_node *dll_insert_after_address(dll_list *list, dll_node *prev, void *data)
{
	if (!list)
		return NULL;
	dll_node *new_node = dll_node_create(list, data);
	list->size++;
	new_node->prev = prev;
	new_node->next = prev->next;
	prev->next = new_node;
	if (prev == list->tail) {
		list->tail = new_node;
		return new_node;
	}
	new_node->next->prev = new_node;
	return new_node;
}

dll_node *dll_insert(dll_list *list, int ind, void *data)
{
	if (!list)
		return NULL;
	if (ind > dll_size(list))
		return NULL;
	if (!ind || !list->head) {
		dll_node *new_node = dll_node_create(list, data);
		new_node->next = list->head;
		if (!list->head)
			list->tail = new_node;
		else
			list->head->prev = new_node;
		list->head = new_node;
		list->size++;
		return new_node;
	}
	return dll_insert_after_address(list,
									dll_get_nth_node(list, ind - 1), data);
}

dll_node *dll_remove_by_address(dll_list *list, dll_node *node) {
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	list->size--;
	if (node->next)
		node->next->prev = node->prev;
	else
		list->tail = node->prev;
	if (node->prev)
		node->prev->next = node->next;
	else
		list->head = node->next;
	node->next = NULL;
	node->prev = NULL;
	return node;
}

dll_node *dll_remove_nth(dll_list *list, int ind)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	if (ind >= dll_size(list))
		return NULL;
	return dll_remove_by_address(list, dll_get_nth_node(list, ind));
}

dll_node *dll_find_first(dll_list *list, void *data,
						 int (*cond)(void *, void *))
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	for (dll_node *nav = list->head; nav; nav = nav->next) {
		if (cond(nav->data, data))
			return nav;
	}
	return NULL;
}

dll_node *dll_find_last(dll_list *list, void *data, int (*cond)(void *, void *))
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	for (dll_node *nav = list->tail; nav; nav = nav->prev) {
		if (cond(nav->data, data))
			return nav;
	}
	return NULL;
}

dll_node *dll_insert_sorted(dll_list *list, void *data,
							int (*cond)(void *, void *))
{
	dll_node *prev = dll_find_last(list, data, cond);
	if (!prev)
		return dll_push_front(list, data);
	return dll_insert_after_address(list, prev, data);
}

void dll_clear(dll_list *list)
{
	while (!dll_is_empty(list))
		dll_pop_back(list);
}

void dll_free(dll_list **p_list)
{
	dll_clear(*p_list);
	if (*p_list)
		free(*p_list);
	*p_list = NULL;
}

void dll_for_each(dll_list *list, void (*func)(void *))
{
	if (!list)
		return;
	for (dll_node *nav = list->head; nav; nav = nav->next)
		func(nav->data);
}

void *dll_reduce(dll_list *list, void *acc, void (*func)(void *, void *))
{
	if (!list)
		return acc;
	for (dll_node *nav = list->head; nav; nav = nav->next)
		func(nav->data, acc);
	return acc;
}

dll_node *dll_push_front(dll_list *list, void *data)
{
	return dll_insert(list, 0, data);
}

dll_node *dll_push_back(dll_list *list, void *data)
{
	return dll_insert(list, dll_size(list), data);
}

void *dll_front(dll_list *list)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	return list->head->data;
}

void *dll_back(dll_list *list)
{
	if (!list)
		return NULL;
	if (!list->head)
		return NULL;
	return list->tail->data;
}

void dll_pop_front(dll_list *list)
{
	dll_node *node = dll_remove_nth(list, 0);
	if (node)
		dll_node_free(list, &node);
}

void dll_pop_back(dll_list *list)
{
	dll_node *node = dll_remove_nth(list, dll_size(list) - 1);
	if (node)
		dll_node_free(list, &node);
}

void dll_pop_by_address(dll_list *list, dll_node *node)
{
	dll_node *tmp = dll_remove_by_address(list, node);
	if (!tmp)
		return;
	dll_node_free(list, &tmp);
}

dll_node *dll_insert_node_after_address(dll_list *list, dll_node *prev,
										dll_node *node)
{
	if (!list)
		return NULL;
	list->size++;
	node->prev = prev;
	node->next = prev->next;
	prev->next = node;
	if (prev == list->tail) {
		list->tail = node;
		return node;
	}
	node->next->prev = node;
	return node;
}

dll_node *dll_insert_node(dll_list *list, int ind, dll_node *node)
{
	if (!list)
		return NULL;
	if (ind > dll_size(list))
		return NULL;
	node->next = NULL;
	node->prev = NULL;
	if (!ind || !list->head) {
		node->next = list->head;
		if (!list->head)
			list->tail = node;
		else
			list->head->prev = node;
		list->head = node;
		list->size++;
		return node;
	}
	return dll_insert_node_after_address(list,
										dll_get_nth_node(list, ind - 1), node);
}

dll_node *dll_push_front_node(dll_list *list, dll_node *node)
{
	return dll_insert_node(list, 0, node);
}

dll_node *dll_push_back_node(dll_list *list, dll_node *node)
{
	return dll_insert_node(list, dll_size(list), node);
}

int dll_count(dll_list *list, int (*func)(void *))
{
	if (!list)
		return 0;
	int cnt = 0;
	for (dll_node *nav = list->head; nav; nav = nav->next)
		cnt += !!func(nav->data);
	return cnt;
}

void dll_copy_func(void *data, void *new_list)
{
	dll_list *list = new_list;
	dll_push_back(list, data);
}

dll_list *dll_copy(dll_list *list)
{
	dll_list *new_list = dll_create(list->data_size, list->free_func);
	return dll_reduce(list, new_list, dll_copy_func);
}
