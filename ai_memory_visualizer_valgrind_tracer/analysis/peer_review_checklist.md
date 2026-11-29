# Peer Review Readiness Check

## 1. Project Overview

This project investigates C memory behavior through
memory maps, Valgrind diagnostics, and crash analysis.

The objective is to explain the causes of memory
errors rather than simply identify their symptoms.

The programs are demonstration examples created
because the original starter files were unavailable.

## 2. Memory Model Understanding

Automatic local variables have lifetimes associated
with their blocks and function invocations.

Each recursive invocation has its own parameter
objects and execution state.

Dynamically allocated memory has a separate lifetime
that begins with successful allocation and ends
with deallocation.

Returning from a function does not automatically
release dynamically allocated memory.

The code responsible for owning an allocation must
ensure that it is eventually released using free().

In heap.c, main() owns the allocated block and
releases it before returning.

In leak.c, main() loses the only reference to the
allocated block without releasing it.

## 3. Pointer and Aliasing Reasoning

Two independent pointer variables can contain the
same address and refer to the same object.

In aliasing.c, p and q initially refer to x.

Writing through q changes the value of x, which
can also be observed through p.

Reassigning q to the address of y does not change
the address stored in p.

After free(), the allocated object's lifetime ends.

Pointers referring to that object no longer provide
valid references to a live object.

Dereferencing such a pointer can cause undefined
behavior.

Assigning NULL to one pointer does not update
other pointers that previously aliased the object.

## 4. Valgrind Interpretation

### Memory Leak

Program: leak.c

The allocated block becomes unreachable when
the only pointer to it is overwritten with NULL.

The allocation is not released using free().

Classification: memory leak due to lost ownership.

### Invalid Read

Program: invalid_read.c

The program dereferences a pointer after the
allocated object's lifetime has ended.

Classification: heap use-after-free.

### Invalid Write

Program: invalid_write.c

The program allocates storage for two integers
but attempts to write to a third element.

The allocation is still alive, but the accessed
location is outside its valid boundaries.

Classification: heap buffer overflow.

### Uninitialized Memory

Program: uninitialized.c

The program uses the contents of allocated storage
before initializing them.

The allocation is alive and within bounds, but
its contents have not been initialized.

Classification: use of uninitialized heap memory.

## 5. Crash Root Cause

Program: crash.c

The program allocates an integer, initializes it,
releases it, and assigns NULL to the pointer.

It then attempts to evaluate *p.

The pointer does not designate a valid object.

The root cause is a null pointer dereference,
which causes undefined behavior.

On the target Linux platform, the attempted
access is expected to trigger SIGSEGV.

The segmentation fault is the observable
consequence, not the root cause.

This error is distinct from a direct use-after-free
because p was explicitly assigned NULL before
the invalid dereference.

## 6. Critical Use of AI

AI was used to generate memory maps, propose
possible error classifications, and suggest
possible explanations and fixes.

AI-generated explanations are hypotheses that
must be checked against source code and runtime
evidence.

### AI Limitation

The initial AI-generated analyses contained
predicted program outputs and Valgrind diagnostics
rather than independently observed results.

Predicted results cannot be treated as evidence
of successful execution.

The actual runtime logs must be inspected and
compared with these predictions.

### Incorrect Candidate Explanation

An AI-generated candidate explanation classified
the crash in crash.c as a use-after-free.

This classification is incorrect because the
pointer was assigned NULL after deallocation.

The final invalid operation is a null pointer
dereference.

### Incomplete Candidate Fix

Assigning NULL after free() was suggested as a
possible way to prevent the crash.

However, crash.c already performs that assignment.

The program must also avoid dereferencing NULL.

These candidate explanations demonstrate why
AI suggestions require independent verification.

## 7. Final Self-Check

- [ ] Memory lifetimes are explicitly explained.
- [ ] Stack and heap memory are distinguished.
- [ ] Heap ownership and deallocation are explained.
- [ ] Pointer relationships and aliasing are clear.
- [ ] Dangling pointers are correctly identified.
- [ ] Valgrind findings match actual runtime evidence.
- [ ] Each memory error is connected to source code.
- [ ] The crash is explained through a causal chain.
- [ ] AI usage and limitations are documented.
- [ ] All analyses have been independently reviewed.
- [ ] The use of replacement programs is approved.

## 8. Submission Files

- analysis/memory_maps.md
- analysis/valgrind_analysis.md
- analysis/crash_report.md

Supporting Valgrind reports are available in
analysis/logs/ if the logging commands completed
successfully.

## Conclusion

Understanding memory errors requires tracking
object lifetimes, pointer relationships, ownership,
allocation boundaries, and initialization.

Valgrind provides runtime evidence, while AI
provides candidate explanations.

Neither replaces independent reasoning about
the source code.
