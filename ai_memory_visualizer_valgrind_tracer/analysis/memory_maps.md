## 1. stack_example

Address prefix is `0x7ffc6314`. Only the last four hex digits show.

| Depth | `local_int` addr (= `p_local`) | `local_int` value | `local_buf` addr | `local_buf[0]` | `marker` addr | `marker` value |
|-------|--------------------------------|-------------------|------------------|----------------|---------------|----------------|
| 0     | 0234                           | 100               | 0210             | A              | 026c          | 0              |
| 1     | 0204                           | 101               | 01e0             | B              | 023c          | 10             |
| 2     | 01d4                           | 102               | 01b0             | C              | 020c          | 20             |
| 3     | 01a4                           | 103               | 0180             | D              | 01dc          | 30             |
| 4     | 0174                           | 104               | 0150             | E              | 01ac          | 40             |

Summary: Five calls each have their own variables, and every address moves 48 bytes lower per depth.  
`p_local` equals `&local_int` in every frame. `marker` is 56 bytes above `local_int`, which a 48-byte frame cannot hold, so check where the source declares it.

## 2. heap_example

| Address | Likely object (inferred) | Gap from previous | Pointer that holds it | Data   |
|---------|--------------------------|-------------------|-----------------------|--------|
| ...46b0 | alice structure          | n/a               | `alice`               | age=30 |
| ...46d0 | alice name buffer        | 32 bytes          | alice's `name`        | n/a    |
| ...46f0 | bob structure            | 32 bytes          | `bob`                 | age=41 |
| ...4710 | bob name buffer          | 32 bytes          | bob's `name`          | n/a    |

| If this is never freed                          | Valgrind report (predicted)                         |
|-------------------------------------------------|-----------------------------------------------------|
| alice structure, name pointer lost              | Structure "definitely lost", name "indirectly lost" |
| A name buffer only                              | Name "definitely lost"                              |
| A structure a live variable still holds at exit | "still reachable" (not a true leak)                 |

Summary: The first table shows four heap blocks 32 bytes apart, with no shared addresses and so no aliasing.  
The second table lists three ways the deliberate leak could appear in Valgrind. The output does not show which block leaks.

## 3. aliasing_example

| Step | Event                   | `a`     | `b`                | Block state | Result                            |
|------|-------------------------|---------|--------------------|-------------|-----------------------------------|
| 1    | Allocate block, set `a` | ...96b0 | not set            | allocated   | n/a                               |
| 2    | `a[2] = 22`             | ...96b0 | not set            | allocated   | `a[2]` = 22                       |
| 3    | `b = a`                 | ...96b0 | ...96b0            | allocated   | alias created                     |
| 4    | Print both              | ...96b0 | ...96b0            | allocated   | `a[2]` = `b[2]` = 22              |
| 5    | `free(a)`               | ...96b0 | ...96b0 (dangling) | freed       | block lifetime ends               |
| 6    | Read `b[2]`             | ...96b0 | ...96b0            | freed       | 1599172584, a use-after-free read |
| 7    | Write `b[3] = 1234`     | ...96b0 | ...96b0            | freed       | a use-after-free write            |

Summary: `a` and `b` hold one address, so they refer to one block. `free(a)` ends the block but changes neither pointer, so `b` dangles.  
Steps 6 and 7 are the two invalid accesses that Valgrind should report.

## 4. crash_example

| Step | Event                                | Memory state               |
|------|--------------------------------------|----------------------------|
| 1    | Program prints `requesting n=0`      | `n` = 0                    |
| 2    | A pointer becomes NULL (inferred)    | `p` = 0x0, no object there |
| 3    | Code accesses address 0x0 (inferred) | address 0x0 is not mapped  |
| 4    | Processor signals a page fault       | n/a                        |
| 5    | Kernel sends SIGSEGV                 | process stops              |
| 6    | Shell prints "Segmentation fault"    | exit status usually 139    |

Summary: The table shows the chain from `n = 0` to a NULL pointer to an access at an unmapped address, which ends the process.  
The exact line and whether the access is a read or a write are not known from the output.


# WORK IN PROGRESS
