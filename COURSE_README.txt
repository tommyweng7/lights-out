15-122 Principles of Imperative Computation
Lights Out

==========================================================

Files you won't modify:
   lib/contracts.h           - Contracts for C
   lib/xalloc.h              - NULL-checking allocation
   lib/boards.h              - Useful board functions
   lib/lightsout.h           - Lightsout functions
   lib/hdict.h               - Dictionaries, implemented as hash tables
   lib/bdict.h               - Board dictionaries
   lib/queue.h               - Queues
   lib/solution.h            - Solutions
   lib/*.o                   - machine-specific object files
   *.o                       - machine-specific object files
   Makefile                  - Utility for building this project

Files you may modify for testing and bonus, but SHOULD NOT SUBMIT:
   lib/bitvector.h           - Interface to bit vectors

Files you may extend:
   bitvector.c               - Bit vector implementation
   bitvector-test.c          - Your unit tests for bitvector.c (optional)
   bdict-test.c              - Your unit tests for bdict.c (optional)
   move-test.c               - Your unit tests for moves in lightsout.c (optional)

Files that don't exist yet:
   bdict.c                   - Bit vector hashtable wrapper implementation
   lightsout.c               - Lights out solver
   bitvector-large.c         - Bit vector implementation for large boards (Bonus)
   lightsout-fast.c          - Fast lights out solver for large boards (Bonus)
   boards/my-large-board.txt - Some large board (Bonus)

==========================================================

Compiling your bitvector unit tests (with -DDEBUG)
   % make bitvector-test
   % ./bitvector-test

Compiling your bdict unit tests (with -DDEBUG)
   % make bdict-test
   % ./bdict-test

Compiling your make_move/solved unit tests (with -DDEBUG)
   % make move-test
   % ./move-test

Compiling and running your lights out solver (with -DDEBUG)
   % make
   % ./lightsout-d boards/2x2-0.txt              # solvability only
   % ./lightsout-d -V boards/2x2-0.txt           # verify solution
   % ./lightsout-d -R boards/2x2-0.txt           # replay solution

Compiling and running your lights out solver (without -DDEBUG)
   % make
   % ./lightsout boards/2x2-0.txt                # solvability only
   % ./lightsout -V boards/2x2-0.txt             # verify solution
   % ./lightsout -R boards/2x2-0.txt             # replay solution

Compiling and running your lights out solver for large boards
   % make lightsout-fast
   % ./lightsout-fast boards/my-large-board.txt

==========================================================

Submitting from the command line on andrew:
   % autolab122 handin lightsout lightsout.c bdict.c bitvector.c bitvector-large.c lightsout-fast.c
then display autolab's feedback by running:
   % autolab122 feedback

Creating a tarball to submit with autolab.andrew.cmu.edu web interface:
   % tar -czvf handin.tgz lightsout.c bdict.c bitvector.c bitvector-large.c lightsout-fast.c

You may omit bitvector-large.c and lightsout-fast until you do the associated task.
