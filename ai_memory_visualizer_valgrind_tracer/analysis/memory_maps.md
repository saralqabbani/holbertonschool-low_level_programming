# AI Memory Visualizer

## Introduction

This analysis describes stack frames, heap allocations,
pointer aliasing, and object lifetimes in four C programs.

Symbolic addresses such as X1, Y1, and H1 are used
instead of actual runtime memory addresses.

The stack diagrams represent a conceptual execution model.
Actual memory layout depends on the compiler and platform.

These programs and their Makefile were created as
demonstration examples because the original starter
files were unavailable.

## 1. Stack Memory (stack.c)

### Step 1: Enter main()

Stack:
    main:
        x = 10 (address X1)

Heap:
    No explicit allocation.

The lifetime of x begins when execution enters its block.

### Step 2: Enter update(&x)

Stack:
    update:
        p = X1
        y = 20
    main:
        x = 10

Heap:
    No explicit allocation.

The pointer p contains the address of x.
The local variable y is a separate object.

### Step 3: Execute *p = y

Stack:
    update:
        p -> main.x
        y = 20
    main:
        x = 20

Writing through p modifies x directly.
It does not modify a separate copy of x.

### Step 4: Return from update()

Stack:
    main:
        x = 20

The lifetimes of p and y have ended.
The variable x remains alive until main() exits.

### Expected output

    Before: 10
    After: 20

## 2. Recursive Stack Frames (recursion.c)

### Step 1: Enter recursive(3)

Stack:
    recursive: n = 3
    main

### Step 2: Enter recursive(2)

Stack:
    recursive: n = 2
    recursive: n = 3
    main

### Step 3: Enter recursive(1)

Stack:
    recursive: n = 1
    recursive: n = 2
    recursive: n = 3
    main

### Step 4: Enter recursive(0)

Stack:
    recursive: n = 0
    recursive: n = 1
    recursive: n = 2
    recursive: n = 3
    main

Each invocation has its own parameter n.
All four parameter objects are alive at this point.

### Step 5: Return from recursive calls

The calls return in reverse order:

    recursive(0)
    recursive(1)
    recursive(2)
    recursive(3)

Each parameter's lifetime ends when its invocation
returns. No explicit heap allocation occurs.

### Expected output

    Enter: 3
    Enter: 2
    Enter: 1
    Enter: 0
    Exit: 0
    Exit: 1
    Exit: 2
    Exit: 3

## 3. Heap Memory (heap.c)

### Step 1: Allocate memory

After a successful malloc:

Stack:
    main:
        p = H1

Heap:
    H1: allocated storage for one int

The allocated storage is not initialized by malloc.
Its contents must not be assumed to be zero.

If malloc fails, p is NULL and the program returns
without dereferencing it.

### Step 2: Initialize allocated memory

After executing *p = 42:

Stack:
    main:
        p -> H1

Heap:
    H1: 42

The pointer object and the allocated object have
different lifetimes.

### Step 3: Free memory

After executing free(p):

Stack:
    main:
        p: indeterminate pointer value

Heap:
    H1: deallocated; object lifetime ended

The pointer variable p still exists, but the allocated
object at H1 no longer exists.

Dereferencing p would cause undefined behavior.
The allocator may reuse the released storage.

### Step 4: Reset pointer

After executing p = NULL:

Stack:
    main:
        p = NULL

Heap:
    No remaining explicit allocation.

Assigning NULL does not restore the freed object.
It replaces the indeterminate pointer value.

### Expected output

    Heap value: 42
    Memory freed

## 4. Pointer Aliasing (aliasing.c)

### Step 1: Initialize variables

Stack:
    x = 10 (address X1)
    y = 30 (address Y1)
    p = X1
    q = X1

Heap:
    No explicit allocation.

p and q are separate pointer objects that refer
to the same integer object x.

### Step 2: Execute *q = 20

Stack:
    x = 20
    y = 30
    p -> x
    q -> x

Both pointers observe the same value of x.

### Step 3: Execute q = &y

Stack:
    x = 20
    y = 30
    p -> x
    q -> y

Reassigning q does not change p.
The two pointers no longer alias the same object.

### Step 4: Execute *q = 40

Stack:
    x = 20
    y = 40
    p -> x
    q -> y

Only y is modified through q.

### Step 5: Exit main()

The lifetimes of x, y, p, and q end.
There is no explicit heap allocation to release.

### Expected output

    x = 20
    x = 20, y = 40
    *p = 20, *q = 40

## 5. AI Explanation Review and Correction

### Example 1: Object lifetime after free()

An intentionally incorrect AI-generated explanation
used for review:

"After free(p), the pointer automatically becomes NULL."

This statement is incorrect.

The free() function ends the lifetime of the allocated
object. It does not assign NULL to the pointer variable.

The pointer value becomes indeterminate when the
pointed-to object's lifetime ends.

The corrected memory map distinguishes the deallocated
heap object from the still-existing pointer variable.

An explicit assignment, p = NULL, is required to give
p a null pointer value.

### Example 2: Pointer aliasing

An intentionally incorrect AI-generated explanation
used for review:

"Changing q to point to y also changes p."

This statement is incorrect because p and q are
independent pointer variables.

Although they initially contain the same address,
reassigning q changes only the value stored in q.

The corrected memory map shows p pointing to x
and q pointing to y after reassignment.

## 6. Runtime Validation

The programs should be compiled using the Makefile
and executed normally without Valgrind.

The expected outputs above must be compared with
the actual terminal outputs.

Matching output supports the predicted value changes
and recursive call order, but does not independently
prove every memory address or object lifetime.

## Conclusion

Stack variables have lifetimes associated with their
execution scopes and function invocations.

Dynamically allocated objects remain alive until
their storage is deallocated.

Pointer variables and their target objects have
independent lifetimes.

Multiple pointers can refer to the same object,
but reassigning one pointer does not reassign another.

Accurate memory maps must distinguish object identity,
pointer values, allocation state, and object lifetime.
