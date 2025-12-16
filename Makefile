##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for my_printf.
##

SRC = lib/pool/diucso.c \
      lib/pool/xfnz.c \
      lib/pool/e.c \
      lib/pool/e2.c \
      lib/pool/a.c \
      lib/pool/a2.c \
      lib/pool/w_diucso.c \
      lib/pool/w_xfa.c \
      lib/pool/w_nz.c \
      lib/pool/my_printf.c \
      lib/pool/functions.c \
      lib/function_setting_up.c \
      setting_up.c

OBJ = $(SRC:.c=.o)

NAME = libmy.a

all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)
	clang setting_up.c -L. -lmy -D_GNU_SOURCE -o setting_up

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm setting_up

re:     clean fclean all
