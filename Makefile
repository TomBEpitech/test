##
## EPITECH PROJECT, 2025
## my_radar
## File description:
## Makefile for the my_radar project
##

NAME    =   my_radar

CC      =   epiclang

SRC     =   src/main.c        \
            src/physics.c     \
            src/parser.c	  \
			src/cleanup.c

OBJ     =   $(SRC:.c=.o)

CFLAGS  =   -I./include -W -Wall -Wextra

LDFLAGS =   -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re