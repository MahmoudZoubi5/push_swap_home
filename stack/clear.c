/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:08:51 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:08:52 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	clear(t_stack **st)
{
	t_stack	*need_del;

	if (!st)
		return ;
	while ((*st) != NULL)
	{
		need_del = (*st);
		(*st) = (*st)->next;
		delone(need_del);
	}
	st = NULL;
}
