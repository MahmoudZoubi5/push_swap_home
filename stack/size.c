/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   size.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 12:25:09 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/11/29 16:40:21 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

unsigned int	stack_size(t_stack *st)
{
	unsigned int	size;

	size = 0;
	while (st != NULL)
	{
		size++;
		st = st->next;
	}
	return (size);
}
