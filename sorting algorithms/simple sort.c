/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalzubi <oalzubi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 17:12:21 by oalzubi           #+#    #+#             */
/*   Updated: 2026/12/01 20:58:55 by oalzubi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	index_of(t_stack *stack, int value)
{
	int	index = 0;

	while (stack)
	{
		if (stack->value == value)
			return (index);
		stack = stack->next;
		index++;
	}
	return (-1);
}

void	simple_selection_sort(t_stack **stack_a, t_stack **stack_b)
{
	t_stack *min_node;
	t_stack *current = *stack_a;

	while (*stack_a)
	{
		min_node = *stack_a;
		current = *stack_a;
		while (current)
		{
			if (current->value < min_node->value)
				min_node = current;
			current = current->next;
		}
		if (min_node == *stack_a)
			push(stack_a, stack_b);
		else
		{
			while ((*stack_a)->value != min_node->value)
			{
				if (index_of(*stack_a,min_node->value) < stack_size(*stack_a)/ 2)
					rotate(stack_a);
				else
					reverse_rotate(stack_a);
			}
			push(stack_a, stack_b);
		}
	}

	push_all(stack_b, stack_a);
}