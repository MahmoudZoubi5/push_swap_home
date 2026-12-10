/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:08:15 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:08:16 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	decide(t_stack **stack_a, t_stack **stack_b, int bit,
		t_bench *bench)
{
	int	temp_val;
	int	size;

	size = stack_size(*stack_a);
	while (size--)
	{
		temp_val = (*stack_a)->index;
		if ((temp_val >> bit) & 1)
		{
			rotate(stack_a, 'a', bench);
		}
		else
		{
			push(stack_a, stack_b, 'b', bench);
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

void	complex_radix_sort(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	int		bit;
	int		max_bit;
	t_stack	*temp;

	if (!stack_a || !*stack_a || is_sorted(*stack_a))
		return ;
	assign_indices(*stack_a);
	bit = 0;
	max_bit = get_max_bit(stack_size(*stack_a));
	while (bit <= max_bit)
	{
		decide(stack_a, stack_b, bit, bench);
		push_all(stack_b, stack_a, 'a', bench);
		temp = *stack_a;
		while (temp != NULL)
		{
			temp = temp->next;
		}
		bit++;
	}
}
