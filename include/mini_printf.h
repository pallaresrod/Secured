/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** my.h for library
*/

#ifndef HEADER_FILE
    #define HEADER_FILE
    #include <unistd.h>
    #include <stddef.h>
    #include <stdarg.h>
typedef struct format_pointers {
    char format;
    void (*print_func)(va_list *args);
} format_t;
void my_putchar(char c);
void my_extract_nbr(va_list *args);
void my_char(va_list *argcs);
void my_putstr(va_list *args);
void my_perc(va_list *args);
int mini_printf(const char *format, ...);
#endif
