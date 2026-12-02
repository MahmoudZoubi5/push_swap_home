/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 20:42:00 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/01 21:45:15 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	decide(t_stack **stack_a, t_stack **stack_b, int bit, int stack_size)
{
	int	temp_val;
	
	while (stack_size--)
	{
		temp_val = (*stack_a)->value;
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

void	complex_radix_sort(t_stack **stack_a, t_stack **stack_b)
{
	int	size;
	int	bit;

	size = stack_size(*stack_a);
	bit = 0;
	while (bit <= 31) // find the max bit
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