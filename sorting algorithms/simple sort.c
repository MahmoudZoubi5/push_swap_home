/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 17:12:21 by oalzubi           #+#    #+#             */
/*   Updated: 2026/12/02 18:59:03 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	index_of(t_stack *stack, int value)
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

int	find_min(t_stack *s)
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
			push(stack_a, stack_b, 'b', bench);
		}
	}
	push_all(stack_b, stack_a, 'a', bench);
}
