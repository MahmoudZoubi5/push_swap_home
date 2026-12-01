/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:41:16 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/01 19:55:25 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	adaptive_sort(t_stack *stack_a, t_stack *stack_b)
{
	double	disorder;

	disorder = checking_disorder(stack_a);
	if(disorder < 0.2)
	{
		// simple
	}
	else if (disorder < 0.5)
	{
		// medium
	}
	else
	{
		complex_radix_sort(stack_a, stack_b);
	}
}