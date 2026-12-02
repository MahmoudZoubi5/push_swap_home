/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 22:24:44 by oalzubi           #+#    #+#             */
/*   Updated: 2026/12/01 21:31:57 by mahal-zo         ###   ########.fr       */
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

// stack:
t_stack				*new_node(int value, int index);
void				add_back(t_stack **st, t_stack *new);
void				clear(t_stack **st);
t_stack				*last(t_stack *st);
void				delone(t_stack *st);
int					stack_size(t_stack *st);
void				push_all(t_stack **from, t_stack **to);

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
void				push(t_stack **src, t_stack **dest);
void				reverse_rotate(t_stack **stack);
void				rotate(t_stack **stack);
void				swap(t_stack **stack);
void				reverse_rotate(t_stack **stack);

// sort
void				complex_radix_sort(t_stack **stack_a, t_stack **stack_b);
void				medium_chunk_sort(t_stack **a, t_stack **b);
void				simple_selection_sort(t_stack **stack_a, t_stack **stack_b);

// other
double				checking_disorder(t_stack *stack);
void				assign_indices(t_stack *stack);

#endif