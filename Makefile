NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRC			= main.c \
			  checking_disorder.c \
			  Libft/ft_putnbr_fd.c \
			  Libft/ft_split.c \
			  Libft/ft_strcmp.c \
			  Libft/ft_strlen.c \
			  Libft/ft_substr.c \
			  operations/push.c \
			  operations/reverse_rotate.c \
			  operations/rotate.c \
			  operations/swap.c \
			  parsing/check_duplicat_number.c \
			  parsing/flag_checker.c \
			  parsing/flag_checker_hleper.c \
			  parsing/number_checker.c \
			  parsing/parsing.c \
			  stack/add_back.c \
			  stack/add_front.c \
			  stack/clear.c \
			  stack/delone.c \
			  stack/last.c \
			  stack/new_node.c \
			  stack/push_all.c \
			  stack/size.c \
			  sorting\ algorithms/adaptive_sort.c \
			  sorting\ algorithms/assign_indices.c \
			  sorting\ algorithms/complex_sort.c \
			  sorting\ algorithms/medium.sort.c \
			  sorting\ algorithms/sort_small.c \
			  sorting\ algorithms/simple\ sort.c

OBJ			= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I. -c "$<" -o "$@"

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
