#include "tree.h"

tr_tree *tr_tree_create(int data_size, void (*free_func)(void *),
						int (*sort_func)(void *, void *))
{
	tr_tree *tree = malloc(sizeof(tr_tree));
	DIE(!tree, "Tree allocation failed");
	tree->root = NULL;
	tree->data_size = data_size;
	tree->free_func = free_func;
	tree->sort_func = sort_func;
	return tree;
}

tr_node *tr_node_create(tr_tree *tree, tr_node *parent, void *data)
{
	tr_node *node = malloc(sizeof(tr_node));
	DIE(!node, "Tree node allocation failed");
	node->children = NULL;
	node->parent = parent;
	node->data = malloc(tree->data_size);
	DIE(!node->data, "Tree node data allocation failed");
	memcpy(node->data, data, tree->data_size);
	return node;
}

void tr_node_free(void (*free_func)(void *), tr_node **node)
{
	if (free_func)
		free_func((*node)->data);
	ll_free(&(*node)->children);
	free(*node);
	*node = NULL;
}

tr_node *__tr_find_first(tr_node *node, void *data,
						 int (*cond_func)(void *, void *))
{
	if (!node)
		return NULL;
	if (cond_func(node->data, data))
		return node;
	if (ll_is_empty(node->children))
		return NULL;
	for (ll_node * nav = node->children->head; nav; nav = nav->next) {
		tr_node *ret_node = __tr_find_first(nav->data, data, cond_func);
		if (ret_node)
			return ret_node;
	}
	return NULL;
}

tr_node *tr_find_first(tr_tree *tree, void *data,
					   int (*cond_func)(void *, void *))
{
	return __tr_find_first(tree->root, data, cond_func);
}

ll_node *tr_insert_child(tr_tree *tree, tr_node *parent, void *data)
{
	if (!parent)
		return NULL;
	tr_node *new_node_ptr = tr_node_create(tree, parent, data);
	tr_node new_node = *new_node_ptr;
	free(new_node_ptr);
	if (!parent->children)
		parent->children = ll_create(tree->data_size, NULL);
	if (tree->sort_func)
		return ll_insert_sorted(parent->children, &new_node, tree->sort_func);
	return ll_push_front(parent->children, &new_node);
}

ll_node *tr_insert(tr_tree *tree, void *parent_data, void *data,
				   int (*equal_func)(void *, void *))
{
	if (!tree)
		return NULL;
	if (!tree->root) {
		tree->root = tr_node_create(tree, NULL, data);
		return NULL;
	}
	return tr_insert_child(tree,
						   tr_find_first(tree, parent_data, equal_func),
						   data);
}

void tr_remove_child(tr_tree *tree, tr_node *parent, void *data,
					 int (*equal_func)(void *, void *))
{
	ll_node *child_node = ll_find_first(parent->children, data, equal_func);
	tree->free_func(child_node->data);
	ll_pop_by_address(parent->children, ll_find_first(parent->children,
													  data, equal_func));
}

void tr_remove_branch(tr_tree *tree, tr_node **node)
{
	if (!node)
		return;
	if (!(*node))
		return;
	if (ll_is_empty((*node)->children)) {
		tr_node_free(tree->free_func, node);
		return;
	}
	for (ll_node *nav = (*node)->children->head; nav; nav = nav->next) {
		tr_node *data_node = nav->data;
		tr_remove_branch(tree, &data_node);
	}
	tr_node_free(tree->free_func, node);
}

int tr_remove(tr_tree *tree, void *data, int (*equal_func)(void *, void *))
{
	if (!tree)
		return 0;
	tr_node *node = tr_find_first(tree, data, equal_func);
	if (!node)
		return 0;
	if (tree->root == node) {
		tr_remove_branch(tree, &node);
		return 1;
	}
	tr_node *parent = node->parent;
	ll_node *node_list = parent->children->head;
	for (; node_list; node_list = node_list->next) {
		tr_node *tree_node = node_list->data;
		if (equal_func(tree_node->data, data))
			break;
	}
	tr_remove_branch(tree, &node);
	ll_remove_by_address(parent->children, node_list);
	free(node_list);
	return 1;
}

void __tr_for_each(tr_node *node, void *data, void (*func)(void *, void *))
{
	if (!node)
		return;
	func(node->data, data);
	if (!node->children)
		return;
	for (ll_node *nav = node->children->head; nav; nav = nav->next)
		__tr_for_each(nav->data, data, func);
}

void tr_for_each(tr_tree *tree, void *data, void (*func)(void *, void *))
{
	if (!tree)
		return;
	__tr_for_each(tree->root, data, func);
}

void tr_free(tr_tree **p_tree)
{
	tr_tree *tree = *p_tree;
	if (tree->root)
		tr_remove_branch(tree, &tree->root);
	tree->root = NULL;
	free(*p_tree);
}

void tr_for_each_parent(tr_node *node, void *data,
						void (*func)(void *, void *))
{
	while (node) {
		func(node->data, data);
		node = node->parent;
	}
}
