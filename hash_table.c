#include "hash_table.h"

ht_map *ht_create(int hmax,
				  unsigned int (*hash_func)(void *),
				  int (*comp_func)(void *, void *),
				  void (*free_func)(void *))
{
	ht_map *ht = malloc(sizeof(ht_map));
	DIE(!ht, "Hashtable allocation failed");
	ht->buckets = malloc(hmax * sizeof(ll_list *));
	DIE(!ht->buckets, "Hashtable buckets allocation failed");
	for (int i = 0; i < hmax; i++)
		ht->buckets[i] = NULL;
	ht->comp_func = comp_func;
	ht->free_func = free_func;
	ht->hash_func = hash_func;
	ht->hmax = hmax;
	ht->size = 0;
	return ht;
}

ht_data *ht_data_create(void *key, int key_size, void *value, int value_size)
{
	ht_data *data = malloc(sizeof(ht_data));
	DIE(!data, "Hashtable key&value pair allocation failed");
	data->key = malloc(key_size);
	DIE(!data->key, "Hashtable key allocation failed");
	memcpy(data->key, key, key_size);
	data->value = malloc(value_size);
	DIE(!data->value, "Hastable value allocation failed");
	memcpy(data->value, value, value_size);
	return data;
}

ll_node *ht_has_key(ht_map *ht, void *key)
{
	if (!ht)
		return NULL;
	int key_nr = ht->hash_func(key) % ht->hmax;
	ll_list *list = ht->buckets[key_nr];
	if (!list)
		return NULL;
	ll_node *nav = list->head;
	for (; nav; nav = nav->next) {
		ht_data *aux = nav->data;
		if (!ht->comp_func(aux->key, key))
			return nav;
	}
	return NULL;
}

void *ht_get(ht_map *ht, void *key)
{
	ll_node *node = ht_has_key(ht, key);
	if (!node)
		return NULL;
	ht_data *data = node->data;
	return data->value;
}

ll_node *ht_put(ht_map *ht, void *key, int key_size, void *value,
				int value_size)
{
	if (!ht)
		return NULL;
	ht_data *data;
	ll_node *update_node = ht_has_key(ht, key);
	if (update_node) {
		data = update_node->data;
		free(data->value);
		data->value = malloc(value_size);
		DIE(!data->value, "Hashtable data allocation failed");
		memcpy(data->value, value, value_size);
	} else {
		ht->size++;
		data = ht_data_create(key, key_size, value, value_size);
		int key_nr = ht->hash_func(key) % ht->hmax;
		if (!ht->buckets[key_nr])
			ht->buckets[key_nr] = ll_create(sizeof(ht_data), ht->free_func);
		ll_node *tmp = ll_insert(ht->buckets[key_nr], 0, data);
		free(data);
		return tmp;
	}
	return update_node;
}

void ht_remove_entry(ht_map *ht, void *key)
{
	ll_node *node = ht_has_key(ht, key);
	if (!node)
		return;
	ht->size--;
	int key_nr = ht->hash_func(key) % ht->hmax;
	node = ll_remove_by_address(ht->buckets[key_nr], node);
	ll_node_free(ht->buckets[key_nr], &node);
}

int ht_size(ht_map *ht)
{
	return ht->size;
}

int ht_hmax(ht_map *ht)
{
	return ht->hmax;
}

void ht_clear(ht_map *ht)
{
	for (int i = 0; i < ht->hmax; i++)
		ll_free(&ht->buckets[i]);
}

void ht_free(ht_map **ht)
{
	ht_clear(*ht);
	if (*ht) {
		free((*ht)->buckets);
		free(*ht);
	}
}

void ht_for_each(ht_map *ht, void (*func)(void *))
{
	for (int i = 0; i < ht->hmax; i++) {
		ll_list *list = ht->buckets[i];
		if (!ll_is_empty(list))
			ll_for_each(list, func);
	}
}

void *ht_reduce(ht_map *ht, void *acc, void (*func)(void *, void *))
{
	for (int i = 0; i < ht->hmax; i++)
		ll_reduce(ht->buckets[i], acc, func);
	return acc;
}

int ht_count(ht_map *ht, void *data, int (*func)(void *, void *))
{
	int cnt = 0;
	for (int i = 0; i < ht->hmax; i++)
		cnt += ll_count(ht->buckets[i], data, func);
	return cnt;
}

dll_list *ht_get_entries_dll(ht_map *ht, void *data,
							 int (*func)(void *, void *))
{
	if (!ht)
		return NULL;
	dll_list *entries = dll_create(sizeof(ht_data), free);
	for (int i = 0; i < ht->hmax; i++) {
		if (ht->buckets[i]) {
			for (ll_node *nav = ht->buckets[i]->head; nav; nav = nav->next) {
				if (func(nav->data, data))
					dll_push_back(entries, nav->data);
			}
		}
	}
	return entries;
}
