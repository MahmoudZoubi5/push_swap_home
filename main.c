/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:21:51 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/01 21:54:53 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack *copy_stack(t_stack *s)
{
	t_stack *new_stack;

	while (s)
	{
		add_back(&new_stack, new_node(s->value, s->index));
		s = s->next;
	}
	return (new_stack);	
}

int	main(int ac, char **av)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	t_stack *temp;
	int		is_bench;

	is_bench = 0;
	stack_a = parsing(ac, av, &is_bench);
	temp = copy_stack(stack_a);
	ft_printf("befor sort: \n");
	while (temp != NULL)
	{
		ft_printf("%d ", temp->value);
		temp = temp->next;
	}
	temp = copy_stack(stack_a);
	ft_printf("befor sort: \n");
	simple_selection_sort(&temp, &stack_b);
	ft_printf("\nafter simple sort \n");
	while (temp != NULL)
	{
		ft_printf("%d ", temp->value);
		temp = temp->next;
	}
	temp = copy_stack(stack_a);
	ft_printf("befor sort: \n");
	medium_chunk_sort(&temp, &stack_b);
	ft_printf("\nafter medium sort \n");
	while (temp != NULL)
	{
		ft_printf("%d ", temp->value);
		temp = temp->next;
	}
	temp = copy_stack(stack_a);
	ft_printf("befor sort: \n");
	complex_radix_sort(&temp, &stack_b);
	ft_printf("\nafter complex sort \n");
	while (temp != NULL)
	{
		ft_printf("%d ", temp->value);
		temp = temp->next;
	}
	
	
}
