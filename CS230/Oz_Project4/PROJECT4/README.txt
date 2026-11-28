COMPSCI 230 Project - Simulated Parallel Processing

Author: Ozan Bicakci

Files:
  src/scheduler.c
  include/scheduler.h
  Makefile
  README.txt


How to run:
  make
  ./proc_comm_app <number_of_tasks> <max_number_bits>

  example: ./proc_comm_app 8 5


Overview of what i did:

The main process is the scheduler and i fork 3 child processes to act
as the cores. each core has 2 pipes (main_to_core and core_to_main) so
they can talk both ways with main. when a core finishes a task it writes
the result to its pipe and then sends a real time signal so main can
read the result without blocking.

I use SIGRTMIN, SIGRTMIN+1, SIGRTMIN+2 (one per core) since real time
signals get queued and dont get lost like SIGUSR1 can.

The handlers just do ++msg_num[k] (volatile sig_atomic_t) so they stay
atomic. main then checks msg_num[k] > 0 in the loop and reads from the
pipe when it sees a new result.

Scheduling: i scan cores 0..2 and assign the next task to the first
idle one (linear search). when all tasks are done main closes the
write end of every main_to_core pipe so the cores read() returns 0
and they exit. then i waitpid on each child, close the rest of the
pipes, print the results and free everything.


Where each requirement is in the code:

Processes:
  - 3 fork() calls in the for-loop in main (line ~94)
  - waitpid in the cleanup loop (line ~185)

Pipes:
  - two way pipes created at lines 91-92
  - child closes its unused write/read ends at lines 97-98 and the
    other cores' ends at lines 100-105
  - main closes its unused ends at lines 115-118
  - cleanup closes the rest at 180 and 186
  - write with format "task_id_n" at line 153
  - read in core_run line 24 and main loop line 166
  - core detects pipe close when read returns 0 (line 26)

Signals:
  - real time signals SIGRTMIN..SIGRTMIN+2 (lines 85-87)
  - sigaction used to register them (lines 125, 130, 135)
  - handlers only do ++msg_num[k] (lines 15-17)
  - msg_num is volatile sig_atomic_t (line 3)
  - core writes the result first then sends the signal (lines 46-48)

Other:
  - command line args parsed in parse_args (lines 58-73)
  - final output prints "Core k: r1, r2, ..." at lines 189-194
  - logs at the important stages (core creation, task assigned,
    pipe closed, etc.)
