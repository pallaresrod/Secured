/*
** EPITECH PROJECT, 2025
** B-CPE-110-BAR-1-1-secured-gerard.du-pre
** File description:
** main
*/

#include "../include/my.h"

int main(void)
{
    int size = 8;
    hashtable_t *ht = new_hashtable(hash, size);

    ht_insert(ht, "key1", "key1");
    ht_insert(ht, "key2", "key2");
    ht_insert(ht, "key3", "key3");
    ht_insert(ht, "key4", "Hello");
    ht_insert(ht, "key5", "key5");
    ht_dump(ht);
    ht_delete(ht, "key2");
    ht_dump(ht);
    ht_search(ht, "key1");
    delete_hashtable(ht);
    return 0;
}
