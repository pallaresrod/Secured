/*
** EPITECH PROJECT, 2024
** mini printf
** File description:
** mini printf main file
*/

#include "../../include/mini_printf.h"

const format_t formatters[] = {
    {'d', &my_extract_nbr},
    {'i', &my_extract_nbr},
    {'c', &my_char},
    {'s', &my_putstr},
    {'%', &my_perc},
    {'\0', NULL}
};

void mini_printf_loop(int i, va_list *args, const char *format)
{
    int j;

    for (j = 0; formatters[j].format != '\0'; j++) {
        if (format[i] == formatters[j].format) {
            formatters[j].print_func(args);
            break;
        }
    }
}

int mini_printf(const char *format, ...)
{
    int i;
    va_list args;

    va_start(args, format);
    for (i = 0; format[i]; i++) {
        if (format[i] == '%') {
            i++;
            mini_printf_loop(i, &args, format);
        } else
            my_putchar(format[i]);
    }
    va_end(args);
    return 0;
}
