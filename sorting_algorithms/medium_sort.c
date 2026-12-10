/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:08:20 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:08:21 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	max_position(t_stack *stack)
{
	int	max;
	int	pos;
	int	max_pos;

	max = stack->index;
	pos = 0;
	max_pos = 0;
	while (stack)
	{
		if (stack->index > max)
		{
			max = stack->index;
			max_pos = pos;
		}
		stack = stack->next;
		pos++;
	}
	return (max_pos);
}

static void	push_chunk(t_stack **a, t_stack **b, int end, t_bench *bench)
{
	int	i;
	int	count;

	i = 0;
	count = stack_size(*a);
	while (i < count && *a)
	{
		if ((*a)->index <= end)
		{
			push(a, b, 'b', bench);
		}
		else
			rotate(a, 'a', bench);
		i++;
	}
}

static void	push_chunks(t_stack **a, t_stack **b, t_bench *bench)
{
	int	size;
	int	chunk_size;
	int	start;
	int	end;

	size = stack_size(*a);
	chunk_size = 1;
	while (chunk_size * chunk_size < size)
		chunk_size++;
	start = 0;
	while (start < size)
	{
		end = start + chunk_size - 1;
		if (end >= size)
			end = size - 1;
		push_chunk(a, b, end, bench);
		start += chunk_size;
	}
}

static void	push_back(t_stack **a, t_stack **b, t_bench *bench)
{
	int	pos;
	int	size;

	while (*b)
	{
		size = stack_size(*b);
		pos = max_position(*b);
		if (pos <= size / 2)
		{
			while (pos-- > 0)
				rotate(b, 'b', bench);
		}
		else
		{
			while (pos++ < size)
				reverse_rotate(b, 'b', bench);
		}
		push(b, a, 'a', bench);
	}
}

void	medium_chunk_sort(t_stack **a, t_stack **b, t_bench *bench)
{
	if (!a || !*a || is_sorted(*a))
		return ;
	assign_indices(*a);
	push_chunks(a, b, bench);
	push_back(a, b, bench);
}
