/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:07:16 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:07:17 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	swap(t_stack **stack, char op, t_bench *bench)
{
	t_stack	*temp;

	if (!*stack || !((*stack)->next))
		return ;
	temp = (*stack)->next;
	(*stack)->next = temp->next;
	temp->next = *stack;
	*stack = temp;
	if (op == 'a')
	{
		(bench->sa)++;
		write(1, "sa\n", 3);
	}
	else if (op == 'b')
	{
		(bench->sb)++;
		write(1, "sb\n", 3);
	}
	bench->total_ops++;
}

void	swap_a_swap_b(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	swap(stack_a, 's', bench);
	swap(stack_b, 's', bench);
	(bench->ss)++;
	write(1, "ss", 2);
	bench->total_ops--;
}
