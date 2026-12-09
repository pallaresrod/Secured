/*
** EPITECH PROJECT, 2024
** mini printf
** File description:
** utils functions
*/

#include "../../include/mini_printf.h"
#include "../../include/utils.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}

void my_char(va_list *args)
{
    char c = (int)va_arg(*args, int);

    my_putchar(c);
}

void my_perc(va_list *args)
{
    if (args)
        my_putchar('%');
}

static int my_put_nbr(int nb)
{
    if (nb == -2147483648){
        my_putchar('-');
        my_putchar('2');
        my_put_nbr(14783648);
        return 0;
    }
    if (nb <= -1){
        nb = nb * -1;
        my_putchar(45);
    }
    if (nb > 9){
        my_put_nbr(nb / 10);
    }
    my_putchar(nb % 10 + '0');
    return 0;
}

void my_extract_nbr(va_list *args)
{
    int n = va_arg(*args, int);

    my_put_nbr(n);
}

void my_putstr(va_list *args)
{
    char *pointerAddr = va_arg(*args, char *);
    const int size = my_strlen(pointerAddr);

    for (int i = 0; i < size; i++)
        my_putchar(pointerAddr[i]);
}
