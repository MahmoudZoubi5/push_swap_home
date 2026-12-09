*This activity has been created as part of the 42 curriculum by mahal-zo, oalzubi.*

# push_swap

## Description

`push_swap` is an algorithmic project in C that sorts a list of unique integers in ascending order using two stacks (`a` and `b`) and a restricted set of stack operations. Starting with all input integers in stack `a` and an empty stack `b`, the program calculates and prints on standard output the shortest sequence of operations required to sort stack `a`.

The program implements four sorting strategies selectable via command-line flags (`--simple`, `--medium`, `--complex`, and `--adaptive` as default), measures initial stack disorder before sorting, and provides an optional `--bench` mode that reports sorting statistics on standard error.

---

## Instructions

### Compilation

Compile the project using `make` (compiled with `cc -Wall -Wextra -Werror`):

```sh
make        # build the push_swap executable
make clean  # remove object files
make fclean # remove object files and push_swap
make re     # rebuild from scratch
```

### Execution

```sh
./push_swap [flags] <numbers...>
```

Numbers can be passed as separate arguments or inside quoted space-separated strings. Duplicate values, non-integers, and numbers outside the `int` range (`INT_MIN` to `INT_MAX`) display `Error\n` on standard error. Running the program without arguments or with an already sorted list produces no output.

**Available flags:**

| Flag | Description |
|---|---|
| `--simple` | Force the $O(n^2)$ selection-based algorithm |
| `--medium` | Force the $O(n\sqrt{n})$ chunk-based algorithm |
| `--complex` | Force the $O(n \log n)$ LSD binary radix algorithm |
| `--adaptive` | Automatically select a strategy based on disorder (default) |
| `--bench` | Print disorder percentage, strategy, and operation counts to `stderr` |

**Examples:**

```sh
./push_swap 2 1 3
./push_swap "4 67 3 87 23"
./push_swap --complex 5 4 3 2 1
./push_swap --bench 4 67 3 87 23 >/dev/null
```

---

## Algorithms

### Preprocessing: Disorder Metric & Rank Normalization

* **Disorder Metric:** Before performing any moves, the program computes a disorder value in $[0, 1]$ representing how far stack `a` is from ascending order ($0$ = already sorted, $1$ = reverse sorted).
* **Rank Normalization:** For `--medium` and `--complex`, each node's integer value is mapped to a zero-based rank (`0` to `n - 1`) corresponding to its sorted index, allowing negative and arbitrary integer values to be handled uniformly.

### 1. Simple Strategy (`--simple`) — Selection Sort ($O(n^2)$)

* **Method:** Repeatedly finds the minimum element in stack `a`, rotates it to the top via the shortest path (`ra` or `rra`), and pushes it to stack `b` (`pb`). Once stack `a` is empty, all elements are pushed back to `a` (`pa`). Inputs of size $\le 5$ use a dedicated minimal-move routine ($\le 2$ operations for 3 elements, $\le 12$ operations for 5 elements).
* **Justification & Complexity:** Acts as the $O(n^2)$ baseline algorithm. Each of the $n$ extractions takes up to $n / 2$ rotations, yielding $O(n^2)$ operations in the Push_swap model and $O(n)$ auxiliary space.

### 2. Medium Strategy (`--medium`) — Chunk Sort ($O(n\sqrt{n})$)

* **Method:** Partitions normalized ranks into chunks of size $\approx \sqrt{n}$. Elements within the current rank range are pushed from `a` to `b` (`pb`), rotating `b` (`rb`) when needed to keep smaller values toward the bottom. Once `a` is empty, elements are returned from `b` to `a` in descending order by rotating the maximum rank to the top of `b` and executing `pa`.
* **Justification & Complexity:** Grouping ranks into $\sqrt{n}$ chunks bounds the scan and rotation cost per element during distribution and re-collection to $O(\sqrt{n})$, resulting in $O(n\sqrt{n})$ operations overall and $O(n)$ space.

### 3. Complex Strategy (`--complex`) — LSD Binary Radix Sort ($O(n \log n)$)

* **Method:** Processes normalized ranks bit by bit from the least significant bit (LSB) to the most significant bit (MSB). For each bit position, elements with bit `0` are pushed to `b` (`pb`), while elements with bit `1` are rotated to the bottom of `a` (`ra`). After inspecting all $n$ elements, all nodes in `b` are pushed back to `a` (`pa`).
* **Justification & Complexity:** Non-comparative bitwise partitioning avoids nested search loops and guarantees predictable scaling on large inputs. It executes $\lceil \log_2 n \rceil$ passes with at most $2n$ operations per pass, achieving $O(n \log n)$ operations and $O(n)$ space.

### 4. Adaptive Strategy (`--adaptive`, default)

The adaptive strategy selects the internal algorithm at runtime according to the measured disorder:

| Disorder Regime | Threshold | Selected Technique | Time Upper Bound | Space |
|---|---|---|---|---|
| **Low disorder** | $\text{disorder} < 0.2$ | Simple selection / small sort | $O(n^2)$ | $O(n)$ |
| **Medium disorder** | $0.2 \le \text{disorder} < 0.5$ | Chunk-based sorting | $O(n\sqrt{n})$ | $O(n)$ |
| **High disorder** | $\text{disorder} \ge 0.5$ | LSD binary radix sort | $O(n \log n)$ | $O(n)$ |

* **Rationale for Thresholds:**
  * **$< 0.2$:** Nearly sorted inputs have minimal inversions, making direct extraction faster in practice than paying the fixed multi-pass overhead of chunking or radix bit passes.
  * **$0.2 \le \text{disorder} < 0.5$:** Moderate disorder introduces too many inversions for $O(n^2)$ extraction to remain efficient, whereas chunk sorting resolves local clusters in $O(n\sqrt{n})$ operations without full $\log_2 n$ bitwise passes.
  * **$\ge 0.5$:** Heavily disordered inputs approach worst-case inversion counts; LSD radix sort guarantees $O(n \log n)$ scaling well below the 100-number ($< 700$ ops) and 500-number ($< 5500$ ops) benchmark thresholds.

---

## Contributions

* **`mahal-zo`:** Argument parsing and input validation, stack data structure and core stack operations (`sa`, `pb`, `ra`, `rra`, etc.), simple and adaptive sorting logic, and `--bench` statistics tracking.
* **`oalzubi`:** Disorder metric calculation, rank normalization, medium (chunk) and complex (radix) sorting algorithms, Makefile, and edge-case testing.

---

## Resources

* [Sorting Algorithms — Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm)
* [Radix Sort — GeeksforGeeks](https://www.geeksforgeeks.org/radix-sort/)
* Linux / POSIX manual pages (`man 2 write`, `man 3 malloc`, `man 3 free`)

### AI Usage

AI tools were used during this project to review algorithmic time and space complexity arguments under the Push_swap operation model, verify edge cases for input parsing and small-stack sorting ($n \le 5$), and refine the structure of this `README.md`. All C source code, data structures, and sorting implementations were written, debugged, and validated by both learners.
