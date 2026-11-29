# Valgrind & AI Memory Tracer

## Introduction

This analysis connects Valgrind diagnostics to concrete
memory behavior, including object lifetimes, pointer
ownership, invalid memory access, and initialization.

The programs are demonstration examples created because
the original starter files were unavailable.

The diagnostics described below are expected results
that must be verified against the actual Valgrind logs.

## 1. Valgrind Commands

The programs are compiled using the Makefile with
debugging information and optimization disabled.

Valgrind is executed using:

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program

These options provide detailed leak information and
help identify the origin of uninitialized values.

## 2. Programs Without Memory Errors

The following programs are expected to complete
without memory errors:

- stack.c
- recursion.c
- heap.c
- aliasing.c

In stack.c, the pointer refers to a live local object
in the caller's stack frame.

In recursion.c, each invocation has an independent
parameter whose lifetime ends when the call returns.

In heap.c, the allocated memory is initialized,
accessed while alive, and released using free().

In aliasing.c, pointer assignments refer to valid
local objects throughout their use.

These behaviors are consistent with the memory maps
documented in memory_maps.md.

## 3. Memory Leak (leak.c)

### Expected Valgrind Diagnostic

    definitely lost: 4 bytes in 1 blocks

The byte count assumes sizeof(int) is four bytes.

### Error Classification

Memory leak due to lost ownership.

### Memory Object

A dynamically allocated block H1 containing one int.

### Memory Trace

After malloc:

    Stack:
        p -> H1
    Heap:
        H1: allocated, uninitialized

After *p = 42:

    Stack:
        p -> H1
    Heap:
        H1: 42

After p = NULL:

    Stack:
        p = NULL
    Heap:
        H1: allocated but unreachable

### Root Cause

The pointer p originally contains the address of H1.
Assigning NULL to p removes the only available
reference to the allocated block.

The allocation remains alive because free() was
never called.

At program termination, Valgrind is expected to
classify the unreachable allocation as definitely lost.

Unlike heap.c, this program loses ownership before
releasing the allocated storage.

## 4. Invalid Read (invalid_read.c)

### Expected Valgrind Diagnostic

    Invalid read of size 4

### Error Classification

Heap use-after-free.

### Memory Object

A dynamically allocated integer at symbolic address H1.

### Memory Trace

Before free(p):

    Stack:
        p -> H1
    Heap:
        H1: 42, alive

After free(p):

    Stack:
        p: indeterminate pointer value
    Heap:
        H1: deallocated, lifetime ended

At printf:

    *p attempts to access the released object.

### Root Cause

The free() function ends the lifetime of the allocated
object.

The pointer variable itself still exists, but it no
longer provides a valid reference to a live object.

Dereferencing it after deallocation causes undefined
behavior.

The error is not caused by printf itself. It is caused
by evaluating *p after the allocation has been freed.

This differs from heap.c, where no dereference occurs
after free().

## 5. Invalid Write (invalid_write.c)

### Expected Valgrind Diagnostic

    Invalid write of size 4

On a platform with four-byte integers, the invalid
address is immediately after an allocated eight-byte
block.

### Error Classification

Heap buffer overflow caused by an out-of-bounds write.

### Memory Object

A dynamically allocated block containing two integers.

### Memory Trace

After malloc:

    Stack:
        p -> H1

    Heap:
        H1[0]: uninitialized
        H1[1]: uninitialized

After the valid assignments:

    Heap:
        H1[0]: 10
        H1[1]: 20

Invalid operation:

    p[2] = 30

### Root Cause

The allocation contains space for exactly two integers.

The valid indices are 0 and 1.

The expression p + 2 produces a one-past-the-end
pointer, which must not be dereferenced.

The assignment to p[2] attempts to write outside the
allocated block.

The allocation is still alive, but the accessed
location is outside its valid bounds.

Calling free(p) afterward does not undo the invalid
write.

## 6. Uninitialized Memory (uninitialized.c)

### Expected Valgrind Diagnostic

    Conditional jump or move depends on
    uninitialised value(s)

### Error Classification

Use of uninitialized heap memory.

### Memory Object

A dynamically allocated block containing storage
for one integer.

### Memory Trace

After malloc:

    Stack:
        p -> H1
    Heap:
        H1: uninitialized

At the conditional expression:

    if (*p == 10)

The program uses the uninitialized contents of H1
to determine its control flow.

### Root Cause

The malloc() function allocates storage but does
not initialize its contents.

The program reads the allocated memory before
storing a valid integer value.

Valgrind tracks the undefined contents and reports
their use in the conditional branch.

The allocation is alive and the address is within
bounds. The problem is initialization, not lifetime
or allocation size.

The memory is subsequently freed, so this error
does not necessarily produce a memory leak.

## 7. AI Explanation Review and Correction

### Example 1: Memory Leak

An intentionally incorrect AI explanation used
as a review exercise:

"Assigning NULL to a pointer automatically releases
the memory allocated by malloc."

This explanation is incorrect.

The assignment changes only the value stored in
the pointer variable.

It does not release the allocated heap object.

In leak.c, the allocation remains alive but becomes
unreachable because its only reference is lost.

The corrected classification is a memory leak
due to lost ownership.

### Example 2: Invalid Write

An intentionally incorrect AI explanation used
as a review exercise:

"The invalid write occurs because the allocated
memory has already been freed."

This explanation is incorrect.

In invalid_write.c, free(p) occurs after the invalid
assignment.

The allocated object is still alive when p[2] is
accessed.

The actual error is an out-of-bounds write because
the allocation contains only two integers.

The corrected analysis distinguishes an allocation
bounds violation from a lifetime violation.

### Example 3: Uninitialized Memory

An intentionally incorrect AI explanation used
as a review exercise:

"malloc initializes the allocated memory to zero."

This statement is incorrect.

malloc does not guarantee initialized contents.

Even if the underlying bytes happen to contain zero,
the program must not assume that an integer has been
properly initialized.

The corrected analysis identifies the conditional
expression as a use of uninitialized memory.

## 8. Runtime Verification

The actual Valgrind reports are stored in:

    analysis/logs/

The reported error types, source locations, allocation
sizes, and error summaries must be compared with
the predictions in this document.

Additional diagnostics, if present, must also be
classified and explained.

A successful program exit does not prove that its
memory operations were valid.

## Conclusion

Valgrind diagnostics correspond to specific memory
misuses:

- Memory leaks result from allocations that are not
  properly released.
- Use-after-free violates object lifetime.
- Buffer overflow violates allocation boundaries.
- Uninitialized memory use violates initialization
  requirements.

Correct memory reasoning requires tracking allocation
state, object lifetime, pointer ownership, memory
boundaries, and initialization independently.
