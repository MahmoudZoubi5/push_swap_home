/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 12:07:59 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/09 17:30:01 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	no_argument(int size)
{
	return (size == 1);
}

t_stack	*parsing(int ac, char **av, t_bench *bench, int *flag)
{
	t_stack	*stack;

	stack = NULL;
	if (no_argument(ac))
	{
		ft_printf("Error\n");
		return (NULL);
	}
	*flag = check_flags(&av[1], bench);
	if (flag == -1)
	{
		ft_printf("Error\n");
		return (NULL);
	}
	stack = check_number(&av[1]);
	if (stack == NULL || check_duplicate_number(stack))
	{
		ft_printf("Error\n");
		return (NULL);
	}
	return (stack);
}
