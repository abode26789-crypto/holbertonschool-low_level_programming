# Valgrind memory analysis

## Method

Memcheck 3.24.0 was run with `--leak-check=full --show-leak-kinds=all --track-origins=yes`. The supplied Makefile flags include `-g`. A local link override pointed to an identical glibc loader build with debug symbols available. The original `heap_example.c` source was used unchanged.

## Heap example — observed leak

Memcheck reported **6 bytes in 1 block definitely lost**, at `person_new` line 21, called by `main` line 51. This is Alice's separate name allocation: five characters and a null terminator. No invalid access or uninitialized-value warnings appeared in this run.

At line 69, `person_free_partial(alice)` calls `free(p)` at line 41. This releases the `Person` struct and loses the only live pointer to Alice's name. The name allocation remains live and unreachable. Bob's name and struct are freed separately in the correct order at lines 66–67. In the early-return branch at lines 54–60, the successfully allocated person's name would also be lost if the other creation failed. That branch was identified by inspection.

### AI review

An initial AI summary described it as “the allocation for Alice is leaked.” That was incomplete. The allocation stack identifies line 21, which reserves the characters. The separate struct allocation at line 14 is released at line 41. The report distinguishes the lifetime of each allocation and identifies the ownership link that disappears.

## Aliasing example — observed valid path and source findings

GCC 14.2 rejects the original with the Makefile's `-Werror`, flagging the former alias at lines 40, 42, 44 and 45 after `free(a)` at line 38. A temporary copy that ends after line 38 was checked with identical Memcheck flags. It printed 22 through both pointers and reported **0 errors and 0 bytes in use at exit**. Those Memcheck results apply only to that copy.

| Original line | Classification | Object and lifetime |
| --- | --- | --- |
| 38 | Lifetime ends | One allocation from line 12, shared by `a` and `b` after line 34, is released. |
| 40 | Indeterminate pointer evaluation | `%p` evaluates `b`. There is no explicit array-element read in this expression. |
| 42 | Use-after-free read | `b[2]` attempts to read the former third integer. |
| 44 | Use-after-free write | `b[3]` attempts to write the former fourth integer. |
| 45 | Use-after-free read | `b[3]` attempts to read the former fourth integer. |

These four lines were classified from the original source and compiler diagnostics. There is no Memcheck trace for those original post-free lines in this report. Line 40 is different from the subsequent element accesses, so an array-access diagnostic should not be attributed to the address print without tool evidence. The block was freed, so the source shows a lifetime violation rather than a lost allocation. See [memory maps](memory_maps.md) for the ownership transfer and alias relationship.
