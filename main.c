/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahal-zo <mahal-zo@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:21:51 by mahal-zo          #+#    #+#             */
/*   Updated: 2026/12/09 21:00:24 by mahal-zo         ###   ########.fr       */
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

static void	write_bench_disorder(double disorder)
{
	int	value;

	value = (int)(disorder * 10000);
	write(2, "[bench] disorder: ", 18);
	ft_putnbr_fd(value / 100, 2);
	write(2, ".", 1);
	ft_putnbr_fd(value % 100 / 10, 2);
	ft_putnbr_fd(value % 10, 2);
	write(2, "%\n", 2);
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

void	print_bench(t_bench bench)
{
	write_bench_disorder(bench.disorder);
	write(2, "[bench] strategy: ", 18);
	write(2, bench.strategy, ft_strlen(bench.strategy));
	write(2, "\n[bench] total_ops: ", 20);
	ft_putnbr_fd(bench.total_ops, 2);
	write(2, "\n", 1);
	write_bench_counts(bench);
}

int	main(int ac, char **av)
{
	t_bench	bench = {0};
	t_stack	*stack_a;
	int		flag;

	stack_a = parsing(ac, av, &bench, &flag);
	if (stack_a == NULL)
		return (0);
	controller(flag, stack_a, &bench);
	if (bench.is_bench == 1)
		print_bench(bench);
	return (0);
}


// void	main(int ac, char **av)
// {
// 	t_stack	*stack_a;
// 	t_stack	*stack_b;
// 	t_stack	*temp;
// 	int		is_bench;

// 	is_bench = 0;
// 	stack_a = parsing(ac, av, &is_bench);
// 	temp = copy_stack(stack_a);
// 	ft_printf("befor sort: \n");
// 	while (temp != NULL)
// 	{
// 		ft_printf("%d ", temp->value);
// 		temp = temp->next;
// 	}
// 	// temp = copy_stack(stack_a);
// 	// ft_printf("befor sort: \n");
// 	// simple_selection_sort(&temp, &stack_b);
// 	// ft_printf("\nafter simple sort \n");
// 	// while (temp != NULL)
// 	// {
// 	// 	ft_printf("%d ", temp->value);
// 	// 	temp = temp->next;
// 	// }
// 	// temp = copy_stack(stack_a);
// 	// ft_printf("befor sort: \n");
// 	// medium_chunk_sort(&temp, &stack_b);
// 	// ft_printf("\nafter medium sort \n");
// 	// while (temp != NULL)
// 	// {
// 	// 	ft_printf("%d ", temp->value);
// 	// 	temp = temp->next;
// 	// }
// 	temp = copy_stack(stack_a);
// 	// complex_radix_sort(&temp, &stack_b);
// 	ft_printf("\nafter complex sort \n");
// 	while (temp != NULL)
// 	{
// 		ft_printf("%d ", temp->value);
// 		temp = temp->next;
// 	}
// }

// int	main(int ac, char **av)
// {
// 	t_stack	*stack_a;
// 	t_stack	*stack_b;
// 	t_stack *temp;
// 	int		is_bench;

// 	is_bench = 0;
// 	stack_a = parsing(ac, av, &is_bench);
// 	temp = copy_stack(stack_a);
// 	ft_printf("befor sort: \n");
// 	while (temp != NULL)
// 	{
// 		ft_printf("%d ", temp->value);
// 		temp = temp->next;
// 	}
// 	// temp = copy_stack(stack_a);
// 	// ft_printf("befor sort: \n");
// 	// simple_selection_sort(&temp, &stack_b);
// 	// ft_printf("\nafter simple sort \n");
// 	// while (temp != NULL)
// 	// {
// 	// 	ft_printf("%d ", temp->value);
// 	// 	temp = temp->next;
// 	// }
// 	// temp = copy_stack(stack_a);
// 	// ft_printf("befor sort: \n");
// 	// medium_chunk_sort(&temp, &stack_b);
// 	// ft_printf("\nafter medium sort \n");
// 	// while (temp != NULL)
// 	// {
// 	// 	ft_printf("%d ", temp->value);
// 	// 	temp = temp->next;
// 	// }
// 	temp = copy_stack(stack_a);
// 	complex_radix_sort(&temp, &stack_b);
// 	ft_printf("\nafter complex sort \n");
// 	while (temp != NULL)
// 	{
// 		ft_printf("%d ", temp->value);
// 		temp = temp->next;
// 	}

// }

// #include "push_swap.h"

// t_stack	*copy_stack(t_stack *s)
// {
// 	t_stack	*new_stack;

// 	new_stack = NULL; // ضروري جداً لتجنب الـ Segfault
// 	while (s)
// 	{
// 		add_back(&new_stack, new_node(s->value, s->index));
// 		s = s->next;
// 	}
// 	return (new_stack);
// }

// int	is_sorted(t_stack *s)
// {
// 	while (s && s->next)
// 	{
// 		if (s->value > s->next->value)
// 			return (0);
// 		s = s->next;
// 	}
// 	return (1);
// }

// void	print_and_check(char *name, t_stack *s, t_stack *b)
// {
// 	ft_printf("\n--- %s ---\nResult: ", name);
// 	if (is_sorted(s) && b == NULL)
// 		ft_printf("\033[0;32m[SORTED OK]\033[0m\n");
// 	else
// 		ft_printf("\033[0;31m[NOT SORTED / B NOT EMPTY]\033[0m\n");
// 	while (s)
// 	{
// 		ft_printf("%d ", s->value);
// 		s = s->next;
// 	}
// 	ft_printf("\n");
// }

// int	main(int ac, char **av)
// {
// 	t_stack	*stack_a;
// 	t_stack	*stack_b;
// 	t_stack	*temp;
// 	int		is_bench;

// 	is_bench = 0;
// 	stack_b = NULL;
// 	stack_a = parsing(ac, av, &is_bench);

// 	// 1. Test Simple Selection Sort
// 	temp = copy_stack(stack_a);
// 	stack_b = NULL;
// 	simple_selection_sort(&temp, &stack_b);
// 	print_and_check("Simple Selection Sort", temp, stack_b);

// 	// 2. Test Medium Chunk Sort
// 	temp = copy_stack(stack_a);
// 	stack_b = NULL;
// 	medium_chunk_sort(&temp, &stack_b);
// 	print_and_check("Medium Chunk Sort", temp, stack_b);

// 	// 3. Test Complex Radix Sort
// 	temp = copy_stack(stack_a);
// 	stack_b = NULL;
// 	complex_radix_sort(&temp, &stack_b);
// 	print_and_check("Complex Radix Sort", temp, stack_b);

// 	return (0);
// }