/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checking_disorder.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:23 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:09:24 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	checking_disorder(t_stack *stack)
{
	t_stack	*current;
	t_stack	*runner;
	double	disorder_count;
	double	total_count;

	current = stack;
	disorder_count = 0;
	total_count = 0;
	while (current)
	{
		runner = current->next;
		while (runner)
		{
			if (current->value > runner->value)
				disorder_count++;
			total_count++;
			runner = runner->next;
		}
		current = current->next;
	}
	if (total_count == 0)
		return (0);
	return (disorder_count / total_count);
}
