/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_back.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:08:38 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:08:39 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	add_back(t_stack **st, t_stack *new)
{
	t_stack	*lastnode;

	if ((*st) == NULL)
	{
		add_front(st, new);
	}
	else
	{
		lastnode = last(*st);
		lastnode->next = new;
	}
}
