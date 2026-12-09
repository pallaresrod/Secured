/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hashtable
*/

#include "../include/my.h"

hashtable_t *new_hashtable(int (*hash)(char *, int), int len)
{
    hashtable_t *hashtable = NULL;

    if (!hash || len <= 0)
        return NULL;
    hashtable = malloc(sizeof(hashtable_t));
    if (!hashtable)
        return NULL;
    hashtable->items = malloc(sizeof(node_t *) * len);
    if (!hashtable->items) {
        free(hashtable);
        return NULL;
    }
    for (int i = 0; i < len; i++)
        hashtable->items[i] = NULL;
    hashtable->size = len;
    hashtable->hash = hash;
    return hashtable;
}

void delete_hashtable(hashtable_t *ht)
{
    node_t *next = NULL;

    if (!ht)
        return;
    for (int i = 0; i < ht->size; i++) {
        for (node_t *current = ht->items[i]; current; current = next) {
            next = current->next;
            free(current->key);
            free(current->value);
            free(current);
        }
    }
    free(ht->items);
    free(ht);
}

int ht_insert(hashtable_t *ht, char *key, char *value)
{
    node_t *node = find_node(ht, key);
    char *new_value = NULL;
    int hash_result = 0;
    int index = 0;

    if (!ht || !key || !value)
        return 84;
    if (node) {
        new_value = my_strdup(value);
        if (!new_value)
            return 84;
        free(node->value);
        node->value = new_value;
        return 0;
    }
    hash_result = ht->hash(key, ht->size);
    index = get_index(ht, hash_result);
    node = create_node(hash_result, key, value);
    if (!node)
        return 84;
    node->next = ht->items[index];
    if (ht->items[index])
        ht->items[index]->prev = node;
    ht->items[index] = node;
    return 0;
}

int ht_delete(hashtable_t *ht, char *key)
{
    node_t *current = find_node(ht, key);

    if (!current)
        return 84;
    if (current->prev)
        current->prev->next = current->next;
    else
        ht->items[get_index(ht, current->hash)] = current->next;
    if (current->next)
        current->next->prev = current->prev;
    free(current->key);
    free(current->value);
    free(current);
    return 0;
}

char *ht_search(hashtable_t *ht, char *key)
{
    node_t *item = find_node(ht, key);

    if (!item)
        return NULL;
    return item->value;
}
