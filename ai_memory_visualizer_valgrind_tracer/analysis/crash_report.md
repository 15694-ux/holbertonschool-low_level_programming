The following is the AI analysis of the crash example.

# crash_example: summary

Line numbers come from the source code as you pasted it.

## 1. What happened

The program stops with the signal SIGSEGV at line 32. Line 32 is
`nums[0] = 42;`. Valgrind reports an invalid write of 4 bytes at address
`0x0`.

## 2. Cause, in order

1. Line 25 sets `n` to 0.
2. Line 30 calls `allocate_numbers(0)`.
3. The function returns `NULL` at line 10. It does not call `malloc`.
4. Line 30 stores the `NULL` in `nums`.
5. The program does not check `nums`.
6. Line 32 writes 4 bytes to the address in `nums`. This address is `0x0`.
7. Address `0x0` is not mapped to memory. The processor signals a fault.
8. The kernel sends SIGSEGV. The process stops.
9. Lines 34 and 36 do not run.

## 3. Root cause

The function returns `NULL` to show a failure. The function `main` does
not read this signal. The fixed value `n = 0` starts the failure path in
each run. For this reason, the crash is deterministic.

## 4. Why the memory access is not valid

| Fact                                  | Meaning                               |
|---------------------------------------|---------------------------------------|
| Valgrind: address `0x0` is not stack'd, malloc'd or (recently) free'd | No object exists at this address. |
| Valgrind: access not within mapped region | The operating system maps no memory here. |
| C rules                               | A write through `NULL` is undefined behavior. |
| `nums` never pointed to an object     | No lifetime applies to this access.   |

A dangling pointer is different. A dangling pointer holds the address of
an object that ended. The pointer `nums` never held a valid address.

## 5. Causes that Valgrind rules out

| Possible cause        | Reason                                         |
|-----------------------|------------------------------------------------|
| Stack overflow        | Address `0x0` is not near the stack            |
| `malloc` failure      | The program does not call `malloc`             |
| Buffer overflow       | No buffer exists                               |
| Use-after-free        | The program allocates nothing                  |
| Uninitialized pointer | Line 24 sets `nums` to `NULL`                  |

## 6. Other causes of the same fault

- The value of `n` comes from user input and is 0 or less.
- A real `malloc` failure returns `NULL`. The program does not check it.

## 7. Fixes

Fix A (minimum fix). Add this code between lines 30 and 32:

```c
if (!nums)
{
    fprintf(stderr, "allocate_numbers failed (n=%d)\n", n);
    return 1;
}
```

Fix B. Check that `n` is more than 0 before the call. Use Fix B with
Fix A.

Fix C (larger change). Return a status code from the function. Pass the
pointer back through a parameter.

The call `free(NULL)` at line 36 is safe. Lines 32 and 34 are not safe.

## 8. Heap summary

Valgrind reports 1,024 bytes "still reachable" at exit. This memory is
probably the `stdout` buffer. The crash stops the normal cleanup. This is
an inference. It is not a leak in your code.

## 9. Verify a fix

1. Build the program with the `Makefile`. The build must pass `-Werror`.
2. Run Valgrind. Make sure that no invalid write occurs.
3. Run the program with `n = 3`. Make sure that the program prints
   `nums[0]=42` and frees the block.
