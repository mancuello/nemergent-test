NAME		= program

SRC			= main.c\
			  src/program.c\
			  src/list.c\
			  src/sort.c

OBJ			= $(SRC:.c=.o)

FLAGS		= -Wall -Wextra -Werror -g -Iinclude

CC			= cc

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -lpthread -o $(NAME)

%.o:%.c
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all