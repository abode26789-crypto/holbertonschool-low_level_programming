# Memory maps

## Stack frames and recursion — `stack_example.c`

Each call of `walk_stack` has its own automatic parameters `depth` and `max_depth`, and its own `marker` (line 21). A caller's `marker` remains live while its recursive child runs. There is no explicit heap allocation in this example.

| Execution point | Live `walk_stack` frames, oldest first | Marker values in those frames |
| --- | --- | --- |
| Enter depth 0 | 0 | 0 |
| Enter depth 1 | 0, 1 | 0, 10 |
| Enter depth 2 | 0, 1, 2 | 0, 10, 20 |
| Enter depth 3 | 0, 1, 2, 3 | 0, 10, 20, 30 |
| Return from depths 3, 2, then 1 | 0, 1, 2 → 0, 1 → 0 | 0, 10, 20 → 0, 10 → 0 |
| Return from depth 0 | None | None |

At each depth, lines 22 and 28 call `dump_frame` separately. While either call is active, its frame contains its own `label`, `depth`, `local_int`, `local_buf`, and `p_local`. At line 7, `p_local` points to that call's `local_int`, so its printed value equals `&local_int`. The array `local_buf` is a separate object. Its first two elements are initialized to a letter and a null terminator. The label pointer refers to a string literal with static storage duration.

`dump_frame` returns before the next recursive call. Its automatic objects cease to exist on return. At depth 3, `dump_frame("enter", 3)` and `dump_frame("exit", 3)` still run as separate calls, even though there is no recursive child between them. The depth-3 `marker` remains live across both calls and its lifetime ends when that activation of `walk_stack` returns.

Built with the supplied Makefile and ran normally. Entries appeared in order 0, 1, 2, 3 and exits in order 3, 2, 1, 0. The `marker` address stayed the same between entry and exit at each depth and differed across recursive activations. The printed addresses of `local_int` and `local_buf` also matched between entry and exit at each depth in this run.

### AI review

The initial AI summary grouped the address matches together: “The local variables have the same addresses at entry and exit for a given depth.” It omitted the difference in object lifetime. Lines 21–29 show that both marker prints refer to the same live object. Lines 3–17 and the two separate call sites show that the matching `dump_frame` addresses reflect storage reuse for different objects in this run. Address reuse is implementation-dependent.

## Heap ownership and aliasing — `aliasing_example.c`

| Execution point | Automatic variables | Heap block |
| --- | --- | --- |
| `make_numbers` starts (lines 4–10) | `main` has `n = 5` and `a = b = NULL`. The callee has its own parameter `n`, loop counter `i`, and pointer `arr`. | None yet. |
| Allocation and initialization (lines 12–17) | `arr` holds the base pointer returned by `malloc`. | One allocation of `5 * sizeof(int)`, initialized to `0, 11, 22, 33, 44`. |
| Return and assignment (lines 19, 30) | The returned pointer value is stored in `a`. The callee's `n`, `i`, and `arr` reach the end of their lifetimes. | The block remains live. `main` is responsible for releasing it. |
| `b = a` (line 34) | `a` and `b` are distinct variables with the same pointer value. Either can read the live array. | A single shared block. Both `a[2]` and `b[2]` designate the same element, with value 22. |
| `free(a)` (line 38) | The pointer variables are still in scope. Their former target is gone and the pointer values become indeterminate when the block's lifetime ends. | The entire array's lifetime ends with this single call. |

If allocation fails, `make_numbers` returns `NULL` and `main` exits before assigning `b` or accessing the array. On the success path, printing `b` with `%p` at line 40 already evaluates an indeterminate pointer value. Reading `b[2]` (line 42), writing `b[3]` (line 44), and reading `b[3]` (line 45) are attempted accesses after the block's lifetime. The C program provides no guaranteed values or outcome for those operations.

With GCC 14.2.0, the supplied Makefile rejects the original aliasing example because `-Werror` promotes the use-after-free warnings at lines 40, 42, 44, and 45 to errors. A temporary local copy ending after `free(a)` built with the supplied Makefile flags and ran normally. Its line 36 printed matching `a` and `b` addresses and the value 22 through each pointer. The remaining lines were reviewed against the original source.

### AI review

The initial AI description focused on the invalid array accesses after `free`. That missed line 40. Although it does not read an array element, the `%p` argument still evaluates `b` after the allocation's lifetime has ended. The corrected map traces the lifetime of the local pointer variable separately from the lifetime of the heap object.

## Source references

- [Stack example](https://github.com/hbtn-edu/ai_memory_visualizer_valgrind_tracer/blob/main/programs/stack_example.c)
- [Aliasing example](https://github.com/hbtn-edu/ai_memory_visualizer_valgrind_tracer/blob/main/programs/aliasing_example.c)
- [CERT C MEM30-C](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/)
