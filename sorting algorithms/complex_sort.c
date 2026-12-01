/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 20:42:00 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/01 20:54:31 by mahal-zo         ###   ########.fr       */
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
			ft_printf("rotate %d\n", temp_val);
		}	
		else
		{
			push(stack_a, stack_b);
			ft_printf("push %d\n", temp_val);
		} 
	}
}


void	complex_radix_sort(t_stack **stack_a, t_stack **stack_b)
{
	int	size;
	int	bit;

	size = stack_size(*stack_a);
	bit = 0;
	while (bit <= 31)
	{
		decide(stack_a, stack_b, bit, size);
		push_all(stack_b, stack_a);
		ft_printf("after marge\n");
		t_stack *temp = *stack_a;
		while (temp != NULL)
		{
			ft_printf("%d ", temp->value);
			temp = temp->next;
		}
		bit++;
	}
}