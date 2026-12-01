/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 17:12:21 by oalzubi           #+#    #+#             */
/*   Updated: 2026/12/01 20:46:56 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	marge(t_stack **stack_a, t_stack **stack_b)
{
	while (*stack_b)
	{
		push(stack_b, stack_a);
	}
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
				// if (index_of(*stack_a,min_node->value) < stack_size(*stack_a)/ 2)
				//  rotate(stack_a);
				// else
				reverse_rotate(stack_a);
			}
			push(stack_a, stack_b);
		}
	}

	marge(stack_a, stack_b);
}