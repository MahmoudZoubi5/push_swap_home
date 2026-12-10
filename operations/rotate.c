/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:07:12 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:07:13 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	rotate(t_stack **stack, char op, t_bench *bench)
{
	t_stack	*temp;
	t_stack	*last;

	if (!*stack || !((*stack)->next))
		return ;
	temp = *stack;
	last = *stack;
	while (last->next)
		last = last->next;
	*stack = temp->next;
	temp->next = NULL;
	last->next = temp;
	if (op == 'a')
	{
		(bench->ra)++;
		write(1, "ra\n", 3);
	}
	else if (op == 'b')
	{
		(bench->rb)++;
		write(1, "rb\n", 3);
	}
	bench->total_ops++;
}

void	rotate_a_rotate_b(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	rotate(stack_a, 'r', bench);
	rotate(stack_b, 'r', bench);
	(bench->rr)++;
	write(1, "rr\n", 3);
	bench->total_ops--;
}
