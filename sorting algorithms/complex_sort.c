/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 20:42:00 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/02 14:16:01 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	decide(t_stack **stack_a, t_stack **stack_b, int bit,
		int stack_size)
{
	int	temp_val;

	while (stack_size--)
	{
		temp_val = (*stack_a)->index;
		if ((temp_val >> bit) & 1)
		{
			rotate(stack_a);
		}
		else
		{
			push(stack_a, stack_b);
		}
	}
}

static int	get_max_bit(int size)
{
	int	max_bit;

	max_bit = 0;
	while (size / 2)
	{
		max_bit++;
		size /= 2;
	}
	return (max_bit + 1);
}

void	complex_radix_sort(t_stack **stack_a, t_stack **stack_b)
{
	int size;
	int bit;
	int max_bit;

	assign_indices(*stack_a);
	size = stack_size(*stack_a);
	bit = 0;
	max_bit = get_max_bit(size);
	while (bit <= max_bit) // find the max bit
	{
		decide(stack_a, stack_b, bit, size);
		push_all(stack_b, stack_a);
		t_stack *temp = *stack_a;
		while (temp != NULL)
		{
			temp = temp->next;
		}
		bit++;
	}
}
