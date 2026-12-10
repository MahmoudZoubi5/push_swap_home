NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRC = main.c \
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
	stack/is_sorted.c \
	sorting_algorithms/adaptive_sort.c \
	sorting_algorithms/assign_indices.c \
	sorting_algorithms/complex_sort.c \
	sorting_algorithms/medium_sort.c \
	sorting_algorithms/sort_small.c \
	sorting_algorithms/simple_sort.c

OBJ = $(SRC:.c=.o)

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
