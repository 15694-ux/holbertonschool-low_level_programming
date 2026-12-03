# Memory maps: stack_example and aliasing_example

This draft uses only the program output. The source code was not read.
Tags show how each fact is known:

- [OUT] = the output shows this fact.
- [INF] = I inferred this fact. Check it against the source code.

Compile and run the programs yourself. Check each [INF] item. Rewrite the
text in your own words before you submit it.

---

## 1. Purpose and method

This report shows how memory changes while two C programs run. It checks
each memory map against the program output.

Procedure:

1. Go to the `programs/` directory.
2. Compile the programs with the provided `Makefile`.
3. Run `stack_example` and `aliasing_example` without Valgrind.
4. Find the points where memory changes: function entry, function exit,
   recursive calls, allocation, free, and pointer assignment.
5. Make a memory map for each point.
6. Compare each memory map with the program output.
7. Correct each memory map that does not agree with the output.

Addresses change in each run. The distances between addresses stay the
same in one program.

## 2. Stack

| Property       | Stack                                 | Heap                                         |
|----------------|---------------------------------------|----------------------------------------------|
| Created by     | Each function call                    | A call to `malloc`                           |
| Removed by     | The return of that function           | A call to `free`                             |
| Variable types | Local variables and pointer variables | Blocks that the program allocates            |
| Address range  | `0x7ffc...` in these outputs          | `0x5955...` and `0x64b1...` in these outputs |

## 3. stack_example

### 3.1 Memory map

The address prefix is `0x7ffc6314`. The table shows the last four hex
digits.

| Depth | `local_int` addr (= `p_local`) | `local_int` value | `local_buf` addr | `local_buf[0]` | `marker` addr | `marker` value |
|-------|--------------------------------|-------------------|------------------|----------------|---------------|----------------|
| 0     | 0234                           | 100               | 0210             | A              | 026c          | 0              |
| 1     | 0204                           | 101               | 01e0             | B              | 023c          | 10             |
| 2     | 01d4                           | 102               | 01b0             | C              | 020c          | 20             |
| 3     | 01a4                           | 103               | 0180             | D              | 01dc          | 30             |
| 4     | 0174                           | 104               | 0150             | E              | 01ac          | 40             |

### 3.2 Stack and heap

- All objects are on the stack [OUT]. All addresses are in the `0x7ffc...`
  range.
- The output shows no heap address. The source code can still use the
  heap, so check it.

### 3.3 Lifetimes

1. The program calls itself five times, from depth 0 to depth 4 [OUT].
2. Each call makes its own `local_int`, `p_local`, `local_buf`, and
   `marker` at `[enter]`.
3. At `[enter]` of depth 4, five calls are active.
4. Each `[exit]` line prints before its call returns. The variables still
   exist at that time.
5. Each call returns in this order: 4, 3, 2, 1, 0.
6. The variables of a call end when that call returns. Any access to them
   after that is not valid.
7. The values at `[exit]` are the same as at `[enter]` [OUT].

### 3.4 Aliases

- In each call, `p_local` holds the address of `local_int` [OUT]. Both
  names refer to the same memory.
- Five alias pairs exist. No pointer refers to the variable of a
  different call [OUT].

### 3.5 Open question

- The stack moves 48 bytes (0x30) lower at each depth [OUT].
- `marker` is 56 bytes above `local_int` [OUT]. A 48-byte space cannot
  hold addresses that are 56 bytes apart.
- So `marker` is probably not in the same stack space as the other
  variables of its depth [INF].
- At each depth, `marker` is 8 bytes above the `local_int` of the
  previous depth. Example: 0x023c is 0x0234 plus 8. This is an idea to
  test [INF].
- Action: Find where the source code declares `marker`. Write the result
  here.

## 4. aliasing_example

### 4.1 Memory map

| Step | Event                   | `a`            | `b`            | Block state | Result                            |
|------|-------------------------|----------------|----------------|-------------|-----------------------------------|
| 1    | Allocate block, set `a` | 0x5955527896b0 | not set        | allocated   | n/a                               |
| 2    | `a[2] = 22`             | 0x5955527896b0 | not set        | allocated   | `a[2]` = 22                       |
| 3    | `b = a`                 | 0x5955527896b0 | 0x5955527896b0 | allocated   | alias created                     |
| 4    | Print both              | 0x5955527896b0 | 0x5955527896b0 | allocated   | `a[2]` = `b[2]` = 22              |
| 5    | `free(a)`               | 0x5955527896b0 | 0x5955527896b0 | freed       | block lifetime ends               |
| 6    | Read `b[2]`             | 0x5955527896b0 | 0x5955527896b0 | freed       | 1599172584, a use-after-free read |
| 7    | Write `b[3] = 1234`     | 0x5955527896b0 | 0x5955527896b0 | freed       | a use-after-free write            |

Steps 1 to 3 and step 5 come from the code order, not from the output
[INF]. The output shows only steps 4, 6, and 7 [OUT].

### 4.2 Stack and heap

- The block at 0x5955527896b0 is on the heap [INF]. The address is not in
  the stack range, and the program calls `free` on it.
- The pointer variables `a` and `b` are on the stack [INF]. Each holds
  the address of the block.
- Heap memory and stack memory have different lifetimes. The block stays
  after the function returns, unless the program frees it.

### 4.3 Lifetimes

1. The block starts to exist when the program allocates it.
2. The block ends when the program calls `free(a)`.
3. The pointer variables `a` and `b` end when their function returns.
4. `free(a)` does not end `a` or `b`. Both pointers still exist after
   the call.

### 4.4 Alias tracking

1. After step 3, `a` and `b` hold the same address [OUT]. They refer to
   one block.
2. `b` is a copy of the address in `a`. It is not a copy of the data.
3. A write through `a` changes what `b` reads. The reverse is also true.
4. After step 5, `b` is a dangling pointer. It holds the address of
   memory that no longer exists [OUT].
5. After `free(a)`, each access through `a` or `b` is not valid.

### 4.5 The memory misuse

- Step 6 reads freed memory. The value is 1599172584, not 22 [OUT].
- The allocator probably used the freed block for its own data [INF].
  The value can be different in each run.
- Step 7 writes to freed memory. The program does not stop [OUT]. The
  behavior is undefined.
- Valgrind should report an invalid read and an invalid write. This is a
  prediction. Compare it with your real Valgrind output.

## 5. Documented and corrected error
stack_example and byte-gap:
The AI claimed that each frame is 48 bytes. 48 is how far the stack moves per
recursion level. It equals only one if nothing else sits between the calls.

The correction for this is only that it moves 48 bytes per level. There are no
other restrictions or parameters that require being changed or checked.
