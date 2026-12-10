/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   size.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:19 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:09:20 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	stack_size(t_stack *st)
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
