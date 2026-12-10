/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:14 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:09:15 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	push_all(t_stack **from, t_stack **to, char op, t_bench *bench)
{
	while (*from)
	{
		push(from, to, op, bench);
	}
}
