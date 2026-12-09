/*
** EPITECH PROJECT, 2025
** B-CPE-110-BAR-1-1-secured-gerard.du-pre
** File description:
** utils
*/

#include "../../include/my.h"

int get_index(hashtable_t *ht, int hash_result)
{
    int index = hash_result % ht->size;

    if (index < 0)
        index += ht->size;
    return index;
}

node_t *find_node(hashtable_t *ht, char *key)
{
    node_t *current = NULL;

    if (!ht || !key)
        return NULL;
    current = ht->items[get_index(ht, ht->hash(key, ht->size))];
    while (current) {
        if (my_strcmp(current->key, key) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}

node_t *create_node(int hash_result, char *key, char *value)
{
    node_t *node = malloc(sizeof(node_t));

    if (!node)
        return NULL;
    node->key = my_strdup(key);
    node->value = my_strdup(value);
    if (!node->key || !node->value) {
        free(node->key);
        free(node->value);
        free(node);
        return NULL;
    }
    node->hash = hash_result;
    node->prev = NULL;
    node->next = NULL;
    return node;
}
