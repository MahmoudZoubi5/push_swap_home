/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 00:09:28 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/11 00:09:30 by mahal-zo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	controller(int flag, t_stack *stack_a, t_bench *bench)
{
	t_stack	*stack_b;

	stack_b = NULL;
	bench->disorder = checking_disorder(stack_a);
	if (flag == 1)
	{
		bench->strategy = "Simple / O(n²)";
		simple_selection_sort(&stack_a, &stack_b, bench);
	}
	else if (flag == 2)
	{
		bench->strategy = "Medium / O(n√n)";
		medium_chunk_sort(&stack_a, &stack_b, bench);
	}
	else if (flag == 3)
	{
		bench->strategy = "Complex / O(n log n)";
		complex_radix_sort(&stack_a, &stack_b, bench);
	}
	else
		adaptive_sort(&stack_a, &stack_b, bench);
	clear(&stack_a);
	clear(&stack_b);
}

static void	write_bench_counts(t_bench bench)
{
	write(2, "[bench] sa: ", 12);
	ft_putnbr_fd(bench.sa, 2);
	write(2, " sb: ", 5);
	ft_putnbr_fd(bench.sb, 2);
	write(2, " ss: ", 5);
	ft_putnbr_fd(bench.ss, 2);
	write(2, " pa: ", 5);
	ft_putnbr_fd(bench.pa, 2);
	write(2, " pb: ", 5);
	ft_putnbr_fd(bench.pb, 2);
	write(2, "\n[bench] ra: ", 13);
	ft_putnbr_fd(bench.ra, 2);
	write(2, " rb: ", 5);
	ft_putnbr_fd(bench.rb, 2);
	write(2, " rr: ", 5);
	ft_putnbr_fd(bench.rr, 2);
	write(2, " rra: ", 6);
	ft_putnbr_fd(bench.rra, 2);
	write(2, " rrb: ", 6);
	ft_putnbr_fd(bench.rrb, 2);
	write(2, " rrr: ", 6);
	ft_putnbr_fd(bench.rrr, 2);
	write(2, "\n", 1);
}

static void	print_bench(t_bench bench)
{
	int	value;

	value = (int)(bench.disorder * 10000);
	write(2, "[bench] disorder: ", 18);
	ft_putnbr_fd(value / 100, 2);
	write(2, ".", 1);
	ft_putnbr_fd(value % 100 / 10, 2);
	ft_putnbr_fd(value % 10, 2);
	write(2, "%\n", 2);
	write(2, "[bench] strategy: ", 18);
	write(2, bench.strategy, ft_strlen(bench.strategy));
	write(2, "\n[bench] total_ops: ", 20);
	ft_putnbr_fd(bench.total_ops, 2);
	write(2, "\n", 1);
	write_bench_counts(bench);
}

static void	initiate_bench(t_bench *bench)
{
	bench->disorder = 0;
	bench->is_bench = 0;
	bench->strategy = NULL;
	bench->time = NULL;
	bench->total_ops = 0;
	bench->sa = 0;
	bench->sb = 0;
	bench->ss = 0;
	bench->pa = 0;
	bench->pb = 0;
	bench->ra = 0;
	bench->rb = 0;
	bench->rr = 0;
	bench->rra = 0;
	bench->rrb = 0;
	bench->rrr = 0;
}

int	main(int ac, char **av)
{
	t_bench	bench;
	t_stack	*stack_a;
	int		flag;

	initiate_bench(&bench);
	stack_a = parsing(ac, av, &bench, &flag);
	if (stack_a == NULL)
		return (0);
	controller(flag, stack_a, &bench);
	if (bench.is_bench == 1)
		print_bench(bench);
	return (0);
}
