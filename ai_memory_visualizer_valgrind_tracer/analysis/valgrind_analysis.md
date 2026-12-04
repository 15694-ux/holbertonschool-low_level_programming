# Valgrind Analysis

## heap_example
The Valgrind output for heap example indicates there is a memory leak as a result of a block of allocated memory not being freed before program exits.
As memory was allocated but not free'd, it lead to the resulting leak.

```
==1024== Memcheck, a memory error detector
==1024== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==1024== Using Valgrind-3.24.0 and LibVEX; rerun with -h for copyright info
==1024== Command: ./heap_example
==1024==
heap_example: allocations and a deliberate leak
  alice=0x4a55480 name=0x4a554d0 age=30
  bob=0x4a55520 name=0x4a55570 age=41
==1024==
==1024== HEAP SUMMARY:
==1024==     in use at exit: 6 bytes in 1 blocks                        <- bytes and block shown to be in use at exit
==1024==   total heap usage: 5 allocs, 4 frees, 1,066 bytes allocated   <- Explicit declaration of 5 alloc vs 4 free
==1024==
==1024== 6 bytes in 1 blocks are definitely lost in loss record 1 of 1
==1024==    at 0x4844818: malloc (vg_replace_malloc.c:446)
==1024==    by 0x1091CD: person_new (heap_example.c:21)
==1024==    by 0x1092AE: main (heap_example.c:51)
==1024==
==1024== LEAK SUMMARY:
==1024==    definitely lost: 6 bytes in 1 blocks                        <- Allocated memory that was not freed
==1024==    indirectly lost: 0 bytes in 0 blocks
==1024==      possibly lost: 0 bytes in 0 blocks
==1024==    still reachable: 0 bytes in 0 blocks
==1024==         suppressed: 0 bytes in 0 blocks
==1024==
==1024== For lists of detected and suppressed errors, rerun with: -s
==1024== ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)
```

## aliasing_example
The Valgrind output for aliasing example indicates that there is a use after free error as a result of memory being freed then attempting to call it after it was freed.
Having free'd the memory that 'a' was pointing to left both 'a' and 'b' with no address to point to. All attempts to read/write to this address would result in undefined behaviour.
 

```
==738== Memcheck, a memory error detector
==738== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==738== Using Valgrind-3.24.0 and LibVEX; rerun with -h for copyright info
==738== Command: ./aliasing_example
==738==
aliasing_example: aliasing and use-after-free (Valgrind should report it)
  a=0x4a55480 b=0x4a55480 a[2]=22 b[2]=22
  after free(a): b=0x4a55480 (dangling)                                 <- Dangling pointer as a result of 'a' being free'd
==738== Invalid read of size 4
==738==    at 0x1092AD: main (aliasing_example.c:42)
==738==  Address 0x4a55488 is 8 bytes inside a block of size 20 free'd
==738==    at 0x484787F: free (vg_replace_malloc.c:989)
==738==    by 0x109289: main (aliasing_example.c:38)
==738==  Block was alloc'd at
==738==    at 0x4844818: malloc (vg_replace_malloc.c:446)
==738==    by 0x1091A0: make_numbers (aliasing_example.c:12)
==738==    by 0x10922A: main (aliasing_example.c:30)
==738==
  reading b[2]=22
==738== Invalid write of size 4
==738==    at 0x1092CD: main (aliasing_example.c:44)
==738==  Address 0x4a5548c is 12 bytes inside a block of size 20 free'd
==738==    at 0x484787F: free (vg_replace_malloc.c:989)
==738==    by 0x109289: main (aliasing_example.c:38)
==738==  Block was alloc'd at
==738==    at 0x4844818: malloc (vg_replace_malloc.c:446)
==738==    by 0x1091A0: make_numbers (aliasing_example.c:12)
==738==    by 0x10922A: main (aliasing_example.c:30)
==738==
==738== Invalid read of size 4
==738==    at 0x1092DB: main (aliasing_example.c:45)
==738==  Address 0x4a5548c is 12 bytes inside a block of size 20 free'd
==738==    at 0x484787F: free (vg_replace_malloc.c:989)
==738==    by 0x109289: main (aliasing_example.c:38)
==738==  Block was alloc'd at
==738==    at 0x4844818: malloc (vg_replace_malloc.c:446)
==738==    by 0x1091A0: make_numbers (aliasing_example.c:12)
==738==    by 0x10922A: main (aliasing_example.c:30)
==738==
  wrote b[3]=1234
==738==
==738== HEAP SUMMARY:
==738==     in use at exit: 0 bytes in 0 blocks
==738==   total heap usage: 2 allocs, 2 frees, 1,044 bytes allocated
==738==
==738== All heap blocks were freed -- no leaks are possible
==738==
==738== For lists of detected and suppressed errors, rerun with: -s
==738== ERROR SUMMARY: 3 errors from 3 contexts (suppressed: 0 from 0)
```
