/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalzubi <oalzubi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 22:24:44 by oalzubi           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/02 19:00:46 by mahal-zo         ###   ########.fr       */
=======
/*   Updated: 2026/12/02 19:04:59 by oalzubi          ###   ########.fr       */
>>>>>>> 0bf0ed3 (refactor: update author information and improve function signatures in medium.sort.c)
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "printf/ft_printf.h"
# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}					t_stack;

typedef struct s_bench
{
	int				is_bench;
	double			disorder;
	char			*strategy;
	char			*time;
	int				total_ops;
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
}					t_bench;

// stack:
t_stack				*new_node(int value, int index);
void				add_back(t_stack **st, t_stack *new);
void				clear(t_stack **st);
t_stack				*last(t_stack *st);
void				delone(t_stack *st);
int					stack_size(t_stack *st);
void				push_all(t_stack **from, t_stack **to, char op,
						t_bench *bench);

// parse number;
t_stack				*check_number(char **str_array);
int					check_duplicate_number(t_stack *stack);

// parse flag:
int					is_simple(char *flag);
int					is_medium(char *flag);
int					is_complex(char *flag);
int					is_adaptive(char *flag);
int					is_bench(char *flag);
int					is_valid_flag(char *flag);
int					check_flags(char **str_array, int *bench);

// libft:
char				*ft_substr(char const *s, unsigned int start, size_t len);
int					ft_strcmp(char *s1, char *s2);
char				**ft_split(char const *s, char c);
size_t				ft_strlen(const char *s);

// main functions:
t_stack				*parsing(int ac, char **av, int *bench);

// operation
void				push(t_stack **src, t_stack **dest, char op,
						t_bench *bench);
void				swap(t_stack **stack, char op, t_bench *bench);
void				swap_a_swap_b(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				rotate(t_stack **stack, char op, t_bench *bench);
void				rotate_a_rotate_b(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				reverse_rotate(t_stack **stack, char op, t_bench *bench);
void				reverse_rotate_a_reverse_rotate_b(t_stack **stack_a,
						t_stack **stack_b, t_bench *bench);

// sort
void				complex_radix_sort(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
void				medium_chunk_sort(t_stack **a, t_stack **b,
						t_bench *bench);
void				simple_selection_sort(t_stack **stack_a, t_stack **stack_b,
						t_bench *bench);
// other
double				checking_disorder(t_stack *stack);
void				assign_indices(t_stack *stack);

#endif