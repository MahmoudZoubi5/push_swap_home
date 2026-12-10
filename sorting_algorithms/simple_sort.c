/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:08:24 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:08:25 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	index_of(t_stack *stack, int value)
{
	int	index;

	index = 0;
	while (stack)
	{
		if (stack->value == value)
			return (index);
		stack = stack->next;
		index++;
	}
	return (-1);
}

static int	find_min(t_stack *s)
{
	int	min;

	min = s->value;
	while (s)
	{
		if (s->value < min)
			min = s->value;
		s = s->next;
	}
	return (min);
}

void	simple_selection_sort(t_stack **stack_a, t_stack **stack_b,
		t_bench *bench)
{
	int	min_val;

	if (!stack_a || !*stack_a || is_sorted(*stack_a))
		return ;
	while (*stack_a)
	{
		min_val = find_min(*stack_a);
		if (min_val == (*stack_a)->value)
			push(stack_a, stack_b, 'b', bench);
		else
		{
			while ((*stack_a)->value != min_val)
			{
				if (index_of(*stack_a, min_val) < stack_size(*stack_a) / 2)
					rotate(stack_a, 'a', bench);
				else
					reverse_rotate(stack_a, 'a', bench);
			}
			if (is_sorted(*stack_a))
				break ;
			push(stack_a, stack_b, 'b', bench);
		}
	}
	push_all(stack_b, stack_a, 'a', bench);
}
