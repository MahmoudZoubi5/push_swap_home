/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:07:58 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:07:59 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	no_numbers(int size, char **array)
{
	int	num_flags;

	num_flags = 0;
	while (num_flags < size - 1)
	{
		if (is_valid_flag(array[num_flags]))
			num_flags++;
		else
			break ;
	}
	return (size == num_flags + 1);
}

static int	no_argument(int size)
{
	return (size == 1);
}

t_stack	*parsing(int ac, char **av, t_bench *bench, int *flag)
{
	t_stack	*stack;

	stack = NULL;
	*flag = check_flags(&av[1], bench);
	if ((no_argument(ac) || no_numbers(ac, &av[1])) && *flag != -1)
	{
		return (NULL);
	}
	if (*flag == -1)
	{
		write(1, "Error\n", 6);
		return (NULL);
	}
	stack = check_number(&av[1]);
	if (stack == NULL || check_duplicate_number(stack))
	{
		write(1, "Error\n", 6);
		clear(&stack);
		return (NULL);
	}
	return (stack);
}
