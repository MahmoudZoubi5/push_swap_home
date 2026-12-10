/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:07:06 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:07:07 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	reverse_rotate(t_stack **stack, char op, t_bench *bench)
{
	t_stack	*temp;
	t_stack	*last;

	if (!*stack || !((*stack)->next))
		return ;
	temp = *stack;
	while (temp->next->next)
		temp = temp->next;
	last = temp->next;
	temp->next = NULL;
	last->next = *stack;
	*stack = last;
	if (op == 'a')
	{
		(bench->rra)++;
		write(1, "rra\n", 4);
	}
	else if (op == 'b')
	{
		(bench->rrb)++;
		write(1, "rrb\n", 4);
	}
	bench->total_ops++;
}

void	reverse_rotate_a_reverse_rotate_b(t_stack **stack_a, t_stack **stack_b,
		t_bench *bench)
{
	reverse_rotate(stack_a, 'r', bench);
	reverse_rotate(stack_b, 'r', bench);
	(bench->rrr)++;
	write(1, "rrr\n", 4);
	bench->total_ops--;
}
