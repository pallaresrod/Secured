/*
** EPITECH PROJECT, 2024
** my_strdup
** File description:
** Allocates memory and copies the string given
*/

#include <stdlib.h>
#include "../../include/utils.h"

char *my_strdup(char const *src)
{
    char *nsrc;
    int i;

    if (!src)
        return NULL;
    nsrc = malloc(my_strlen(src) + 1);
    if (!nsrc)
        return NULL;
    for (i = 0; src[i] != '\0'; i++)
        nsrc[i] = src[i];
    nsrc[i] = '\0';
    return nsrc;
}
