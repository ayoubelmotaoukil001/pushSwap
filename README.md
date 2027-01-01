*This project has been created as part of the 42 curriculum by ael-mota, sel-khya.*

# push_swap

## Description

`push_swap` is an algorithmic sorting project written in C. Given a list of unique 32-bit signed integers initially loaded onto **stack A**, the program computes and prints a sequence of instructions to sort stack A in ascending order (smallest value at the top) using an auxiliary **stack B** and a restricted set of 11 stack operations.

This implementation targets the 42 `push_swap` v1.3 specification and provides:

- **Four runtime sorting strategies** selectable via command-line flags:
  - `--simple` ($O(n^2)$ min-extraction selection sort)
  - `--medium` ($O(n\sqrt{n})$ rank-indexed chunk sort)
  - `--complex` ($O(n \log n)$ binary LSD radix sort)
  - `--adaptive` (default; dynamically selects among the three strategies based on initial stack disorder)
- **Initial disorder metric** (`compute_disorder`) computed on stack A prior to executing any sorting operations.
- **Optional benchmark mode** (`--bench`) that writes disorder, chosen strategy/complexity, total operations, and per-instruction counts to `stderr` without polluting the instruction stream on `stdout`.
- **Bonus `checker` program** (`make bonus`) that reads instructions from `stdin`, executes them silently on stacks A and B, and verifies whether stack A ends sorted with stack B empty.

---

## Instructions

### Compilation

The project compiles standalone with **no external `libft` dependency** (required helpers such as `ft_split` in `srcs/ft_split.c`, `ft_bzero` and `ft_strcmp` in `srcs/push_swap_utils.c`, `ft_atol` in `srcs/parsing_utils.c`, and `ft_putnbr_fd` in `srcs/print_bench.c` are implemented directly inside `srcs/`).

```bash
make        # Build ./push_swap (-Wall -Wextra -Werror -Iincludes, no relinking)
make bonus  # Build ./checker (-Wall -Wextra -Werror -Iincludes, no relinking)
make clean  # Remove object files (*.o)
make fclean # Remove object files and binaries
make re     # Full rebuild (fclean + all)
```

**Allowed external libc functions** (verified via `nm -u`):
- `./push_swap`: `malloc`, `free`, `write`
- `./checker`: `malloc`, `free`, `read`, `write`

### Usage

```bash
# Default adaptive mode
./push_swap 4 67 3 87 23

# Force a specific strategy
./push_swap --simple 4 67 3 87 23
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23

# Quoted and mixed arguments
./push_swap "4 67 3" 87 23

# Verify output with the bonus checker (or 42's checker_linux)
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG

# Enable --bench and capture diagnostics separately from stdout
ARG="4 67 3 87 23"; ./push_swap --bench $ARG 2> bench.txt | ./checker $ARG
cat bench.txt
```

### Benchmark Output (`--bench`)

When `--bench` is enabled, `print_bench()` in `srcs/print_bench.c` prints an exact 5-line report to `stderr` (fd `2`) using `write()`. For example, running `./push_swap --bench 4 67 3 87 23` outputs:

```text
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 9
[bench] sa: 0 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 4 rb: 0 rr: 0 rra: 1 rrb: 0 rrr: 0
```

Details grounded in `srcs/print_bench.c`:
- Disorder is rounded to two decimal places via `scaled = (int)(dis * 10000.0 + 0.5)` and zero-padded when `scaled % 100 < 10`.
- Complexity labels use UTF-8 notation: `O(n²)`, `O(n√n)`, and `O(n log n)`.
- Per-operation counters are separated by single spaces across two lines (`sa..pb` on line 4, `ra..rrr` on line 5).
- For **already-sorted** inputs with `--bench`, `stdout` remains empty and `stderr` still prints the full 5-line report with `disorder: 0.00%` and `total_ops: 0`.
- Without `--bench`, `stderr` remains completely empty on valid runs.

### Input Rules & Error Handling

Behavior matching `srcs/main.c`, `srcs/parse.c`, `srcs/parsing_utils.c`, and `srcs/stack_init.c`:

- **No arguments (`argc == 1`)**: exits silently with status `0`.
- **Single integer or already sorted**: prints no operations to `stdout` and exits with status `0` (prints `--bench` to `stderr` if requested).
- **Flag parsing (`parse_flags`)**:
  - Leading `--*` tokens are parsed before integer arguments (`--bench` and at most one strategy flag may appear in either order, e.g., `--bench --medium` or `--medium --bench`).
  - Passing conflicting strategies (e.g., `--simple --medium`), duplicate `--bench`, an unknown `--*` flag, flags after numbers, or flags with no numbers (`start >= argc`) triggers an error.
- **Argument tokenization & validation (`parse_args`, `process_tokens`)**:
  - Each numeric argument is split on ASCII space (`' '`) via `ft_split` (tabs are not treated as separators). Empty or space-only arguments are rejected.
  - Syntax (`is_valid_syntax`): optional single leading `+` or `-` followed by one or more digits `'0'`–`'9'`.
  - Range (`ft_atol`): strictly within `[INT_MIN, INT_MAX]` (`-2147483648` to `2147483647`), with early overflow detection inside the parsing loop.
  - Duplicates (`has_duplicate`): rejected across the entire stack (including equivalent numeric forms such as `0`/`-0` and `+5`/`5`).
- **On any error**: all allocated memory (tokens and partially built stack) is freed, `Error\n` is written to `stderr`, and the program exits with status `1`.

---

## Data Structure & Operations

### Data Structures (`includes/push_swap.h`)

Both stacks are implemented as **circular doubly-linked lists** of `t_node`:

```c
typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;
```

- `value`: original 32-bit signed integer.
- `index`: 0-based sorted rank in `[0, n - 1]`, populated by `index_stack()` for `--medium` and `--complex`.
- `next` / `prev`: circular links (`(*stack)->prev` is always the bottom of the stack). This gives $O(1)$ `ra`/`rb` (`*stack = (*stack)->next`), $O(1)$ `rra`/`rrb` (`*stack = (*stack)->prev`), and $O(1)$ tail insertion in `ft_add_back()`.

Runtime state is held in `t_config`:
- `t_strategy strategy` (`START_NONE`, `START_SIMPLE`, `START_MEDIUM`, `START_COMPLEX`, `START_ADAPTIVE`)
- `int bench` (`0` or `1`)
- `t_ops ops` (counters for all 11 operations plus `total`)

### Instruction Set

Implemented across `srcs/ops_swap.c`, `srcs/ops_push.c`, `srcs/ops_rotate.c`, and `srcs/ops_rev_rotate.c`:

| Operation | Effect |
| :--- | :--- |
| `sa` / `sb` | Swap `value` and `index` of the top 2 elements of stack A / stack B |
| `ss` | Execute `sa` and `sb` simultaneously |
| `pa` / `pb` | Detach the top node of B / A and push it onto the top of A / B |
| `ra` / `rb` | Rotate stack A / B upward (top element moves to bottom) |
| `rr` | Execute `ra` and `rb` simultaneously |
| `rra` / `rrb` | Reverse-rotate stack A / B downward (bottom element moves to top) |
| `rrr` | Execute `rra` and `rrb` simultaneously |

- **No-ops**: `sa`/`sb`/`ra`/`rb`/`rra`/`rrb` do nothing (neither printed nor counted) when the target stack has fewer than 2 elements; `pa`/`pb` do nothing when the source stack is empty.
- **Combined ops**: `ss`, `rr`, and `rrr` set a `swapped`/`rotated` flag and emit/count **1** combined operation (`cfg->ops.<op>++`, `cfg->ops.total++`) whenever at least one of the two stacks changed.

---

## Algorithms & Complexity Analysis

All complexities below are analyzed in the **Push_swap operation model** (number of emitted stack instructions), alongside CPU preprocessing and memory usage.

### Disorder Metric (`compute_disorder` in `srcs/algo_adaptive.c`)

Before any moves are executed, `main()` computes the initial disorder of stack A:

$$\text{disorder} = \frac{\text{mistakes}}{\text{total\_pairs}}, \quad \text{total\_pairs} = \frac{n(n - 1)}{2}$$

where each ordered pair $(i, j)$ with $i < j$ and $a_i > a_j$ increments `mistakes`.
- `0.0` for `n <= 1` or an already-sorted stack; `1.0` for a strictly reverse-sorted stack.
- Cost: $O(n^2)$ CPU comparisons, **0 Push_swap operations**, $O(1)$ extra space.

### Small-Input Fast Path ($n \le 5$)

All three sorting entry points (`simple`, `medium`, `complex`) handle small stacks directly before invoking their general algorithms:
- **$n = 2$**: single `sa` (1 op).
- **$n = 3$** (`sort_three` in `srcs/algo_medium_utils.c`): rotates the maximum element to the bottom with at most one `ra` or `rra`, then performs `sa` if the top two are inverted ($\le 2$ ops).
- **$n \in \{4, 5\}$** (`sort_five` in `srcs/algo_medium_utils.c`): repeatedly locates the minimum (`find_min`, `get_pos`), rotates it to the top via the shorter direction (`ra` if `pos <= size / 2`, else `rra`), and executes `pb` until 3 elements remain in A; calls `sort_three()`, then restores B with `pa` ($\le 12$ ops).

### Simple Strategy (`--simple`, $O(n^2)$ — `srcs/algo_simple.c`)

Implements min-extraction selection sort (`selection_sort`):
1. While stack A is non-empty and `!ft_is_sorted(*a)`, find the minimum value in A (`find_min`, `get_pos`).
2. Rotate it to the top via the shortest direction (`rotate_to_top`: `ra` for `pos <= size / 2`, `rra` for `pos > size / 2`).
3. Re-check `!ft_is_sorted(*a)`; if still unsorted, push the minimum to B with `pb` (otherwise stop early).
4. Once A is sorted, push all elements back from B with `pa`.

- **Push_swap operations**: at most $\sum_{k=1}^{n} \lfloor k / 2 \rfloor + 2n \le \frac{n^2}{4} + 2n = O(n^2)$ ops.
- **Space**: $O(n)$ nodes across stacks A and B.

### Medium Strategy (`--medium`, $O(n\sqrt{n})$ — `srcs/algo_medium.c`, `srcs/algo_medium_utils.c`)

Implements a rank-indexed sliding-window chunk sort:
1. **Indexing (`index_stack`)**: assigns each node a 0-based rank in `[0, n - 1]` ($O(n^2)$ CPU, 0 Push_swap ops).
2. **Chunk size (`get_chunk_size`)**: computes `ft_sqrt(size)` (smallest integer $r$ such that $r \ge \text{size} / r$) and returns `(int)(chunk_size * 1.5)` (e.g., `15` for $n = 100$, `34` for $n = 500$).
3. **Distribution (`push_chunks_to_b`)**: maintains a sliding threshold `i` from `0` to `n - 1`:
   - If `(*a)->index <= i`: `pb` followed by `rb`, then `i++` (places lower ranks toward the bottom of B).
   - Else if `(*a)->index <= chunk_size + i`: `pb`, then `i++` (keeps upper-window ranks near the top of B).
   - Else: `ra` (skips out-of-window elements).
4. **Reconstruction (`push_back_to_a`)**: while B is non-empty, locates the maximum `index` in B (`find_max`, `get_pos`), rotates it to the top via shortest direction (`rb` vs `rrb`), and pushes `pa`.

- **Push_swap operations**: with window width $W = \Theta(\sqrt{n})$, distributing elements into roughly sorted bands and extracting maxima from bounded regions in B takes $O(n\sqrt{n})$ operations.
- **Space**: $O(n)$ nodes across stacks A and B.

### Complex Strategy (`--complex`, $O(n \log n)$ — `srcs/algo_complex.c`)

Implements binary LSD (least-significant-bit) radix sort (`radix_sort`):
1. Assigns 0-based ranks via `index_stack()`.
2. Computes the bit count `get_size_of_number(size - 1)` $= \lfloor \log_2(n - 1) \rfloor + 1 = \lceil \log_2(n) \rceil$ (for $n \ge 2$).
3. For each bit position `i` from `0` to `bits - 1`:
   - Inspects all $n$ elements of A: if `((*a)->index >> i) & 1` is `1`, executes `ra`; otherwise executes `pb`.
   - Empties B back onto A with `pa`.

- **Push_swap operations**: each bit pass performs at most $2n$ operations (`pb` + `pa` for 0-bits, `ra` for 1-bits), yielding a strict deterministic upper bound of $2n \lceil \log_2(n) \rceil = O(n \log n)$:
  - $n = 100$ (7 bits): upper ceiling $1{,}400$ ops (exact count: `1084`).
  - $n = 500$ (9 bits): upper ceiling $9{,}000$ ops (exact count: `6784`).
- **Space**: $O(n)$ nodes across stacks A and B.

### Adaptive Strategy (`--adaptive`, default — `srcs/algo_adaptive.c`)

`adaptive()` computes `dis = compute_disorder(*a)` and `size = ft_lssize(*a)`, and dispatches according to the same thresholds reported by `print_adaptive_strategy()` in `srcs/print_bench.c`:

| Condition | Dispatched Function | Bench Complexity Label | Rationale |
| :--- | :--- | :--- | :--- |
| `dis < 0.2 && size <= 50` | `simple()` | `O(n²)` | Small low-disorder inputs can trigger `selection_sort`'s early exit (`!ft_is_sorted(*a)`) without full redistribution. |
| `dis < 0.5` (`0.2 <= dis < 0.5`, or `dis < 0.2 && size > 50`) | `medium()` | `O(n√n)` | Moderate disorder and larger low-disorder stacks avoid $O(n^2)$ blow-up and benefit from chunk windowing with low constant factors (`< 700` for 100, `< 5500` for 500). |
| `dis >= 0.5` | `complex()` | `O(n log n)` | High disorder gets the deterministic $O(n \log n)$ ceiling of binary LSD radix sort. |

**Observed trade-off:** Uniformly random permutations have an expected disorder of `0.50`, so roughly half of random inputs satisfy `dis >= 0.5` and dispatch to `--complex` (`1084` ops for 100, `6784` ops for 500 — consistently in the Good tier), while the other half satisfy `dis < 0.5` and dispatch to `--medium` (consistently in the Excellent tier).

---

## Performance Targets & Testing

### Subject v1.3 Operation Targets

| Input Size | Pass | Good | Excellent |
| :--- | :--- | :--- | :--- |
| 3 integers | $\le 5$ | $\le 3$ | — |
| 5 integers | $\le 15$ | $\le 12$ | — |
| 100 integers | $< 2{,}000$ | $< 1{,}500$ | $< 700$ |
| 500 integers | $< 12{,}000$ | $< 8{,}000$ | $< 5{,}500$ |

Mandatory verification was performed using `norminette`, `nm -u` (confirming only `malloc`, `free`, and `write`), `valgrind --leak-check=full --show-leak-kinds=all`, and an automated test harness checking parsing errors, sorting correctness across all strategies, and exact `--bench` disorder/operation counts. `--simple` serves as the $O(n^2)$ baseline strategy for small inputs, low-disorder cases, and asymptotic comparison against `--medium` and `--complex`.

---

## Bonus (`checker`)

The bonus `checker` program is implemented in `includes/push_swap_bonus.h`, `srcs/checker_bonus.c`, and `srcs/checker_exec_bonus.c`, reusing the shared parsing and stack modules (`srcs/parse.c`, `srcs/parsing_utils.c`, `srcs/push_swap_utils.c`, `srcs/ft_split.c`, `srcs/stack_init.c`) and built via `make bonus`.

- **Execution (`checker_exec_bonus`)**: supports all 11 operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) silently using the same circular doubly-linked list logic as `srcs/ops_*.c`, treating valid operations on empty or single-element stacks as no-ops.
- **Input reading (`read_exec`)**: reads instructions byte-by-byte from `stdin` via `read(0, &c, 1)` up to `\n`, rejecting empty lines, unknown instructions, overlong tokens, or trailing data without a terminating newline.
- **Output & exit behavior**:
  - No arguments (`argc == 1`): exits silently with status `0`.
  - Stack A sorted and stack B empty: prints `OK\n` to `stdout` and exits with status `0`.
  - Stack A unsorted or stack B non-empty: prints `KO\n` to `stdout` and exits with status `0`.
  - Invalid arguments or invalid instruction on `stdin`: frees both stacks, writes `Error\n` to `stderr`, and exits with status `1`.
- **Verification**: validated with `norminette`, `nm -u ./checker` (`malloc`, `free`, `read`, `write`), Valgrind (0 leaks across `OK`, `KO`, and error paths), and end-to-end piped tests against `./push_swap`.

---

## Team Contributions

### ael-mota
- **Sorting strategies**: `srcs/algo_simple.c` (`find_min`, `get_pos`, min-extraction selection sort), `srcs/algo_medium.c` and `srcs/algo_medium_utils.c` (rank indexing, square-root chunk sizing, sliding-window partitioning, `sort_three`, `sort_five`), and `srcs/algo_complex.c` (binary LSD radix sort).
- **Stack operations**: `srcs/ops_swap.c`, `srcs/ops_push.c`, `srcs/ops_rotate.c`, `srcs/ops_rev_rotate.c`.

### sel-khya
- **Entry point & execution flow**: `srcs/main.c` (configuration initialization, disorder evaluation, strategy dispatch, benchmark invocation, cleanup).
- **CLI flag & argument parsing**: `srcs/parse.c` and `srcs/parsing_utils.c` (`parse_flags`, `set_strategy`, `parse_args`, `process_tokens`, `is_valid_syntax`, `has_duplicate`, `ft_atol`, `free_tokens`).
- **Core utilities**: `srcs/push_swap_utils.c` (`ft_strcmp`, `ft_free_stack`, `ft_add_node`, `ft_bzero`).
- **Benchmark reporting**: `srcs/print_bench.c` (`print_bench`, disorder formatting, strategy/complexity reporting, `ft_putnbr_fd`, per-operation `stderr` breakdown).

### Shared (ael-mota & sel-khya)
- **Shared infrastructure & integration**: `srcs/stack_init.c`, `srcs/algo_adaptive.c`, `srcs/ft_split.c`, `includes/push_swap.h`, and `Makefile`.
- **Design & verification**: `t_config` / `t_ops` interface design, adaptive disorder threshold alignment between `algo_adaptive.c` and `print_bench.c`, edge-case and benchmark testing, Valgrind leak auditing, Norminette verification, documentation, and bonus `checker` implementation (`includes/push_swap_bonus.h`, `srcs/checker_bonus.c`, `srcs/checker_exec_bonus.c`).

---

## Resources

- **42 `push_swap` Subject (v1.3)** — specification of the instruction set, disorder metric, strategy flags, `--bench` format, and operation benchmarks.
- Donald E. Knuth, [*The Art of Computer Programming, Volume 3: Sorting and Searching*](https://www-cs-faculty.stanford.edu/~knuth/taocp.html) — foundational analysis of comparison-based and distribution sorting algorithms.
- Wikipedia — [Analysis of algorithms](https://en.wikipedia.org/wiki/Analysis_of_algorithms)
- Wikipedia — [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- Wikipedia — [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- **AI Usage Disclosure**: AI tools were used strictly for reviewing `srcs/print_bench.c`, running Norminette and edge-case audits, writing Valgrind and benchmark test scripts, and drafting/refining `README.md`. All C source files, algorithms, and data structures were written, understood, and verified by the authors.