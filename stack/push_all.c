/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:53:05 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/02 18:55:07 by mahal-zo         ###   ########.fr       */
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
