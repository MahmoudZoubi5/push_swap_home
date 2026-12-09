/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oalzubi <oalzubi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 19:41:16 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/09 16:47:58 by oalzubi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	adaptive_sort(t_stack *stack_a, t_stack *stack_b, t_bench *bench)
{
	double	disorder;

	disorder = checking_disorder(stack_a);
	if (stack_size(stack_a) <= 5)
	{
		simple_selection_sort(&stack_a, &stack_b, bench);
	}
	else if (disorder < 0.2)
	{
		simple_selection_sort(&stack_a, &stack_b, bench);
	}
	else if (disorder < 0.5)
	{
		medium_chunk_sort(&stack_a, &stack_b, bench);
	}
	else
	{
		complex_radix_sort(&stack_a, &stack_b, bench);
	}
}
