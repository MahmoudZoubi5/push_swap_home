*This activity has been created as part of the 42 curriculum by mahal-zo and oalzubi.*

# push_swap

Sort a list of integers using two stacks and a limited set of operations. The
program prints the operations on standard output and can also report sorting
statistics on standard error.

---

## Table of contents

1. [Description](#description)
2. [Instructions](#instructions)
3. [Input rules and error handling](#input-rules-and-error-handling)
4. [Architecture](#architecture)
5. [The disorder metric](#the-disorder-metric)
6. [Rank normalization](#rank-normalization)
7. [Algorithms](#algorithms)
8. [Bench mode](#bench-mode)
9. [Operations](#operations)
10. [Testing](#testing)
11. [Resources](#resources)

---

## Description

There are two stacks, `a` and `b`.

- Stack `a` initially contains the input values.
- Stack `b` starts empty.
- The goal is to sort `a` in ascending order and leave `b` empty.
- The program prints only the operations required to perform the sort.

This implementation provides four strategies:

| Strategy | Complexity class |
|---|---|
| `--simple` | O(n²) |
| `--medium` | O(n√n) |
| `--complex` | O(n log n) |
| `--adaptive` | Automatically selects a strategy |

Before sorting, the program measures disorder and can display statistics with
`--bench`.

---

## Instructions

### Requirements

- A C compiler (`cc`)
- `make`
- Linux or macOS

### Build

```sh
make
```

Useful targets:

```sh
make clean   # remove object files
make fclean  # remove object files and push_swap
make re      # rebuild from scratch
make         # build the push_swap executable
```

The project is compiled with `-Wall -Wextra -Werror`.

### Run

```sh
./push_swap [flags] numbers...
```

Flags can be placed in the argument list:

| Flag | Meaning |
|---|---|
| `--simple` | Use selection sort |
| `--medium` | Use chunk sort |
| `--complex` | Use binary radix sort |
| `--adaptive` | Select a strategy from disorder and stack size |
| `--bench` | Print statistics to standard error |

If no strategy is specified, the adaptive strategy is used.

Numbers can be passed as separate arguments or inside quoted strings:

```sh
./push_swap 3 2 1
./push_swap "3 2 1"
./push_swap "3 2" 1
```

### Examples

```sh
$ ./push_swap 2 1 3
sa
```

```sh
$ ./push_swap --bench 4 67 3 87 23 >/dev/null
[bench] disorder: 68.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 10
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 0 rb: 2 rr: 0 rra: 0 rrb: 1 rrr: 0
```

The values shown by `--bench` depend on the input and selected strategy.

---

## Input rules and error handling

Valid integers must fit in the C `int` range:

- `INT_MIN <= number <= INT_MAX`
- An optional `+` or `-` sign is accepted.
- Arguments are split on spaces.
- Duplicate values are rejected.
- Invalid integers and unknown tokens produce `Error\n` on standard error.

```sh
./push_swap 2147483647 -2147483648
./push_swap "3 2" 1
```

Invalid examples:

```sh
./push_swap 1 2 1
./push_swap 2147483648
./push_swap 12a
./push_swap --unknown 1 2
```

Running the program without arguments prints nothing.

```sh
./push_swap
```

The program also prints nothing for an input that is already sorted.

---

## Architecture

### File layout

```text
push_swap/
├── Makefile
├── README.md
├── push_swap.h
├── main.c
├── checking_disorder.c
├── Libft/
│   ├── ft_putnbr_fd.c
│   ├── ft_split.c
│   ├── ft_strcmp.c
│   ├── ft_strlen.c
│   └── ft_substr.c
├── parsing/
│   ├── parsing.c
│   ├── number_checker.c
│   ├── check_duplicat_number.c
│   ├── flag_checker.c
│   └── flag_checker_hleper.c
├── stack/
│   ├── add_back.c
│   ├── add_front.c
│   ├── clear.c
│   ├── delone.c
│   ├── last.c
│   ├── new_node.c
│   ├── push_all.c
│   └── size.c
├── operations/
│   ├── push.c
│   ├── rotate.c
│   ├── reverse_rotate.c
│   └── swap.c
└── sorting algorithms/
    ├── adaptive_sort.c
    ├── assign_indices.c
    ├── complex_sort.c
    ├── medium.sort.c
    └── simple sort.c
```

### Data model

```mermaid
classDiagram
    class t_stack {
        int value
        int index
        t_stack* next
    }
    class t_bench {
        int is_bench
        double disorder
        char* strategy
        char* time
        int total_ops
        int sa
        int sb
        int ss
        int pa
        int pb
        int ra
        int rb
        int rr
        int rra
        int rrb
        int rrr
    }
    t_stack --> t_stack : next
```

| Type | Role |
|---|---|
| `t_stack` | A node in stack `a` or stack `b`. |
| `t_stack.value` | The original integer value. |
| `t_stack.index` | The normalized rank used by chunk and radix sorting. |
| `t_bench` | Stores benchmark configuration and operation counters. |

### Program workflow

```mermaid
flowchart TD
    A["./push_swap arguments"] --> B{"No arguments?"}
    B -- yes --> Z["Return without output"]
    B -- no --> C["Parse flags"]
    C --> D["Parse and validate numbers"]
    D -- invalid --> E["Write Error to stderr"]
    D -- valid --> F["Measure disorder"]
    F --> G["Choose or run the requested strategy"]
    G --> H{"--bench?"}
    H -- yes --> I["Print statistics to stderr"]
    H -- no --> J["Free stacks"]
    I --> J
    J --> K["Return"]
```

---

## The disorder metric

`checking_disorder()` counts adjacent inverted pairs:

```text
disorder = adjacent pairs where left > right
           ---------------------------------
             number of adjacent pairs
```

Examples:

| Input | Adjacent inversions | Disorder |
|---|---:|---:|
| `1 2 3` | 0 / 2 | 0.00 |
| `3 2 1` | 2 / 2 | 1.00 |
| `3 1 2` | 1 / 2 | 0.50 |

The disorder is measured before sorting. Adaptive sorting uses it to choose
between the simple and medium strategies for larger inputs.

---

## Rank normalization

The complex and medium strategies need normalized positions rather than the
original integer values.

```text
values: 42  -7  900  15
ranks :  2   0    3   1
```

`assign_indices()` replaces each node's `index` with the number of values
smaller than it. This ensures ranks start at zero and have no gaps.

Ranks allow:

- chunk sorting to divide the input into ranges;
- radix sorting to compare integer bits;
- negative and positive values to be handled without special sorting logic.

---

## Algorithms

### 1. Simple, O(n²): selection by minimum

The simple strategy repeatedly finds the minimum value in stack `a`, moves it
to the top using the shortest route, and pushes it to `b`.

After all values have been moved out:

1. Stack `b` contains values pushed from smallest to largest.
2. `push_all()` moves every value back to `a`.

This strategy is selected by `--simple`.

### 2. Medium, O(n√n): chunk sort

The medium strategy assigns ranks and divides them into chunks.

1. Calculate a chunk size close to the square root of the stack size.
2. Push ranks from the lowest chunk to the highest chunk from `a` to `b`.
3. Keep pushing the chunks until `a` is empty.
4. Find the maximum in `b`, rotate it to the top, and push it to `a`.
5. Repeat until `b` is empty.

This strategy is selected by `--medium`.

### 3. Complex, O(n log n): LSD binary radix sort

The complex strategy normalizes all values to ranks, then processes their
binary representation one bit at a time.

For each bit:

1. Move nodes with a zero bit to `b`.
2. Move nodes with a one bit to the bottom of `a` using `ra`.
3. Move nodes from `b` back to `a`.
4. Continue until every bit has been processed.

This is a binary LSD radix sort.

### 4. Adaptive: choose by disorder

The adaptive strategy is the default and uses the following rules:

| Condition | Strategy |
|---|---|
| Stack size is 5 or fewer | Simple |
| Disorder is less than 0.2 | Simple |
| Disorder is at least 0.2 and less than 0.5 | Medium |
| Disorder is at least 0.5 | Complex |

For example:

```text
4 67 3 87 23
adjacent inversions: 3
disorder: 0.75
strategy: complex
```

The actual disorder value is calculated from adjacent stack pairs.

---

## Bench mode

Use `--bench` to print a diagnostic report to standard error:

```sh
./push_swap --bench 3 2 1
```

The report contains:

- disorder percentage;
- strategy name and complexity;
- total operation count;
- individual counters for `sa`, `sb`, `ss`;
- individual counters for `pa`, `pb`;
- individual counters for rotations and reverse rotations.

The operation list is still printed on standard output.

---

## Operations

| Operation | Effect |
|---|---|
| `sa` | Swap the first two elements of `a` |
| `sb` | Swap the first two elements of `b` |
| `ss` | Swap the top two elements of both stacks |
| `pa` | Push the top of `b` onto `a` |
| `pb` | Push the top of `a` onto `b` |
| `ra` | Rotate `a` upward |
| `rb` | Rotate `b` upward |
| `rr` | Rotate both stacks upward |
| `rra` | Reverse-rotate `a` |
| `rrb` | Reverse-rotate `b` |
| `rrr` | Reverse-rotate both stacks |

Operations are printed using `write()`. Each executed operation increments its
counter and the total operation counter.

---

## Testing

### Build check

```sh
make re
```

### Clean build check

```sh
make fclean
make
```

### Simple inputs

```sh
./push_swap 1 2 3
./push_swap 3 2 1
./push_swap --simple 5 4 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --complex 5 4 3 2 1
./push_swap --adaptive 5 4 3 2 1
./push_swap --bench 5 4 3 2 1 >/dev/null
```

### Duplicate and invalid inputs

```sh
./push_swap 1 2 1
./push_swap 12a
./push_swap 2147483648
```

### Random input

Generate 100 random numbers and verify the operation count:

```sh
ARG=$(seq 1 100 | shuf | tr '\n' ' ')
./push_swap $ARG | wc -l
```

Generate 500 random numbers:

```sh
ARG=$(seq 1 500 | shuf | tr '\n' ' ')
./push_swap --bench $ARG >/dev/null
```

To verify the result, use `checker_linux` when it is available:

```sh
ARG=$(seq 1 500 | shuf | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG
```

---

## Resources

- [Sorting algorithms](https://en.wikipedia.org/wiki/Sorting_algorithm)
- C standard library documentation for `write`, `malloc`, and `free`
