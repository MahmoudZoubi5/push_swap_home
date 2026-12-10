/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:08:31 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:08:32 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	sort_three(t_stack **a, t_bench *bench)
{
	if ((*a)->value > (*a)->next->value)
		swap(a, 'a', bench);
	if ((*a)->next->value > (*a)->next->next->value)
	{
		rotate(a, 'a', bench);
		swap(a, 'a', bench);
		reverse_rotate(a, 'a', bench);
	}
	if ((*a)->value > (*a)->next->value)
		swap(a, 'a', bench);
}

static void	move_min_to_top(t_stack **a, int min_idx, int size, t_bench *bench)
{
	if (min_idx == 1)
		swap(a, 'a', bench);
	else if (min_idx <= size / 2)
	{
		while (min_idx > 0)
		{
			rotate(a, 'a', bench);
			min_idx--;
		}
	}
	else
	{
		while (min_idx < size)
		{
			reverse_rotate(a, 'a', bench);
			min_idx++;
		}
	}
}

static void	push_min_to_b(t_stack **a, t_stack **b, t_bench *bench)
{
	t_stack	*current;
	int		min_idx;
	int		min_val;
	int		size;

	size = stack_size(*a);
	current = *a;
	min_val = current->value;
	min_idx = 0;
	while (current)
	{
		if (current->value < min_val)
		{
			min_val = current->value;
			min_idx = size - stack_size(current);
		}
		current = current->next;
	}
	move_min_to_top(a, min_idx, size, bench);
	push(a, b, 'b', bench);
}

static void	sort_five(t_stack **a, t_stack **b, t_bench *bench)
{
	while (stack_size(*a) > 3)
		push_min_to_b(a, b, bench);
	sort_three(a, bench);
	while (*b)
		push(b, a, 'a', bench);
}

void	sort_small(t_stack **a, t_stack **b, t_bench *bench)
{
	t_stack	*current;
	int		size;

	if (!a || !*a || is_sorted(*a))
		return ;
	size = stack_size(*a);
	current = *a;
	while (current->next && current->value < current->next->value)
		current = current->next;
	if (!current->next)
		return ;
	if (size == 2)
		swap(a, 'a', bench);
	else if (size == 3)
		sort_three(a, bench);
	else if (size <= 5)
		sort_five(a, b, bench);
}
