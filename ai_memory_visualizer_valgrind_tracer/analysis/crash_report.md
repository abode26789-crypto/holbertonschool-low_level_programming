# Crash report — null pointer write

## Observed failure

Built the original `crash_example.c` with the supplied Makefile. Ran it with stdout unbuffered. It printed `requesting n=0`, received SIGSEGV, and the shell reported status 139. No source modifications were made for this run.

## Root cause

1. `main` sets the automatic variable `n` to zero at line 25.
2. Line 30 passes zero to `allocate_numbers`. Its condition `n <= 0` at line 9 succeeds, so line 10 returns `NULL`. The `malloc` at line 12 is never reached on this path.
3. Line 30 stores the null pointer in `nums`, an automatic pointer variable in `main`. The variable itself is live and initialized. Its value does not designate any array object.
4. Line 32 attempts to write the first element through `nums` without checking it. The invalid write is a null pointer dereference and has undefined behavior in C. SIGSEGV was the observed outcome of this run.

The pointer variable and input belong to the stack frame. There is no heap block for the requested array on this path, and the attempted write is not within any live object. The subsequent print and cleanup cannot explain the observed fault at the earlier write.

## AI review

An initial AI hypothesis attributed the null pointer to a failed allocation. The code disproves that explanation for this input: execution returns at line 10 before calling `malloc`. A different input could reach an allocation failure, but zero exercises the invalid-size branch. An AI suggestion to guard the return value is consistent with both paths. A suggestion to increase the size alone would still leave allocation failure unhandled.

## Suggested fix

Handle nonpositive sizes before requesting the array, and check the returned pointer before reading or writing any element. Return an error if no array was obtained.
