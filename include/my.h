/*
** EPITECH PROJECT, 2025
** secured [WSL: Ubuntu-24.04]
** File description:
** my
*/

#ifndef MY_H
    #define MY_H
    #include <stdint.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include "hashtable.h"
    #include "utils.h"
    #include "mini_printf.h"
int get_index(hashtable_t *ht, int hash_result);
node_t *find_node(hashtable_t *ht, char *key);
node_t *create_node(int hash_result, char *key, char *value);
#endif
