/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 22:33:07 by oalzubi           #+#    #+#             */
/*   Updated: 2026/12/02 18:08:26 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	push(t_stack **src, t_stack **dest, char op, t_bench *bench)
{
	t_stack	*temp;

	if (!*src)
		return ;
	temp = *src;
	*src = (*src)->next;
	temp->next = *dest;
	*dest = temp;
	if (op == 'a')
	{
		(bench->pa)++;
		write(1, "pa\n", 3);
	}
	else if (op == 'b')
	{
		(bench->pb)++;
		write(1, "pb\n", 3);
	}
	bench->total_ops++;
}
