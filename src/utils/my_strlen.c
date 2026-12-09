/*
** EPITECH PROJECT, 2024
** task 03 my_strlen
** File description:
** Return the number of characters found in a string
*/

#include <stddef.h>

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i]) {
        i++;
    }
    return i;
}
