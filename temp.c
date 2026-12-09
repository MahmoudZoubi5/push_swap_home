
void controler(int flag,t_stack *temp,t_stack *stack_b,t_bench *bench)
{
    if (flag == 1)
        simple_selection_sort(&temp, &stack_b,bench);
    else if (flag == 2)
        medium_chunk_sort(&temp, &stack_b,bench);
    else if (flag == 3)
        complex_radix_sort(&temp, &stack_b,bench);
    else
        adaptive_sort(&temp, &stack_b,bench);
}
