/*
** EPITECH PROJECT, 2025
** B-CPE-110-BAR-1-1-secured-gerard.du-pre
** File description:
** main
*/

#include <stdlib.h>

#include "../include/my.h"

const uint32_t MOD_ADLER = 65521;

/*
** Adler-32: two running sums modulo 65521 (largest prime < 2^16).
** Every byte of the key is used; the table size is not needed because
** the caller does the modulo. The top bit is cleared so the result is
** never negative.
*/
int hash(char *key, int len)
{
    uint32_t a = 1;
    uint32_t b = 0;

    (void)len;
    if (!key)
        return 0;
    for (int i = 0; key[i] != '\0'; i++) {
        a = (a + (unsigned char)key[i]) % MOD_ADLER;
        b = (b + a) % MOD_ADLER;
    }
    return (int)(((b << 16) | a) & 0x7FFFFFFF);
}

void ht_dump(hashtable_t *ht)
{
    node_t *current = NULL;

    if (!ht)
        return;
    for (int i = 0; i < ht->size; i++) {
        mini_printf("[%d]:", i);
        current = ht->items[i];
        while (current) {
            mini_printf("\n> %i - %s", current->hash, current->value);
            current = current->next;
        }
        mini_printf("\n");
    }
}
