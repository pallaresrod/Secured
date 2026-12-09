##
## EPITECH PROJECT, 2024
## Makefile
## File description:
## makefile for secured
##

SRC		=	src/main.c \
			src/hashtable.c \
            src/utils/my_strcmp.c \
            src/utils/mini_printf.c \
            src/utils/mini_printf_utils.c \
            src/utils/my_strdup.c \
            src/utils/my_strlen.c \
            src/utils/utils.c

OBJ		=	$(SRC:.c=.o)

NAME 	=	libhashtable.a

all:	$(NAME)

$(NAME):	$(OBJ)
	gcc -c $(SRC) -Wall -Werror -Wextra
	ar rc $(NAME) $(OBJ)
	make clean

debug:
	gcc $(SRC) -o $(NAME) -g3
	make clean

clean:
	rm -f $(OBJ)
	rm -f *.o

fclean: clean
	rm -f $(NAME)
	rm -f test_hashtable

re:	fclean all

test: all
	gcc -g3 bonus/main.c -Iinclude -lhashtable -L. -o test_hashtable
