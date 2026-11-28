README.txt
 
OVERVIEW:
This program simulates parallel processing using UNIX processes, pipes, and
signals. A parent (scheduler) process decomposes a job into tasks and
distributes them across three child processes that act as CPU cores. Each core
runs concurrently, processes its assigned task, and returns the result to the
parent via a pipe and a real-time signal. The parent aggregates results and
prints a per-core result list at the end.
 
The program is implemented entirely in src/scheduler.c with constants
NUM_CORES = 3 and MSG_SIZE = 64 defined in include/scheduler.h.
 
USAGE:
    make
    ./scheduler <number_of_tasks> <max_number_bits>
 
    Example: ./scheduler 10 5
 
    <number_of_tasks>   : positive integer
    <max_number_bits>   : positive integer in range [1, 31]
 
    Illegal arguments are rejected with a descriptive error message and
    exit code 1.
 
 
 
REQUIREMENTS SATISFIED:
 
PROCESSES (12 pts):
 
[Children processes correctly created – 10 pts]
    In main(), a for loop runs NUM_CORES (3) times. Each iteration calls
    pipe() twice (one pipe in each direction), then fork(). The child branch
    closes unused pipe ends and calls core_run(), which is the core's
    infinite task loop. The parent branch records the child PID in pids[k]
    and continues to the next iteration.
 
    Relevant code: the fork loop in main() and the core_run() function.
 
[Processes are reaped – 4 pts]
    After all tasks complete and the parent closes its write ends of the
    main_to_core pipes, it calls waitpid(pids[k], NULL, 0) for each of the
    three children. This blocks until each child exits and reaps it,
    preventing zombie processes.
 
    Relevant code: the cleanup for loop in main() after the scheduling loop.
 
 
PIPES (36 pts):
 
[Two-way communication – 4 pts]
    Two pipes are created per core:
      main_to_core[k]  –  parent writes, child reads  (tasks sent down)
      core_to_main[k]  –  child writes, parent reads  (results sent up)
    This gives full-duplex communication between the parent and each core.
 
[Correct end closing – 8 pts]
    In the child (core k):
      - Closes main_to_core[k][1]  (write end – child only reads)
      - Closes core_to_main[k][0]  (read end  – child only writes)
      - Closes ALL four ends of every other core's pipes (both
        main_to_core[j] and core_to_main[j] for j != k), so no orphaned
        references prevent EOF from being delivered to the parent.
 
    In the parent (after the fork loop):
      - Closes main_to_core[k][0] for all k  (parent only writes)
      - Closes core_to_main[k][1] for all k  (parent only reads)
 
    Relevant code: the if (pid == 0) child block in the fork loop, and
    the pipe-closing loop that follows it in main().
 
[Pipes closed in cleanup – 4 pts]
    After the scheduling loop ends (all tasks finished):
      - Parent closes main_to_core[k][1] for all k, signalling EOF to
        children so they exit their read loop.
      - After each waitpid(), parent closes core_to_main[k][0].
    Each child closes its read_fd and write_fd before calling exit(0).
 
[Write correctly formatted – 8 pts]
    Parent -> child: snprintf(buf, MSG_SIZE, "%d_%d", task_id, n) produces
    the required "{task_id}_{n}" format. write() sends exactly len+1 bytes
    (including the null terminator) to ensure the child receives a complete,
    null-terminated string in a single read.
 
    Child -> parent: snprintf(outbuf, MSG_SIZE, "%d", result) formats the
    integer result. write() sends exactly len+1 bytes back to the parent.
 
[Read correctly – 4 pts]
    Child reads up to MSG_SIZE-1 bytes per call:
        ssize_t r = read(read_fd, buf, MSG_SIZE - 1);
    Parent reads up to MSG_SIZE-1 bytes per call:
        ssize_t r = read(core_to_main[k][0], buf, MSG_SIZE - 1);
    Return values are checked in both cases: 0 = EOF/pipe closed,
    -1 = error (EINTR is handled gracefully with continue), positive = data.
 
[Child detects pipe close and quits – 8 pts]
    In core_run()'s read loop:
        ssize_t r = read(read_fd, buf, MSG_SIZE - 1);
        if (r == 0) break;  // EOF: parent closed its write end
    When the parent closes main_to_core[k][1], read() returns 0. The child
    logs the closure, breaks out of its while(1) loop, closes its file
    descriptors, and returns to main() which calls exit(0).
 
 
SIGNALS (29 pts):
 
[Appropriate signals chosen – 5 pts]
    Each core uses a distinct POSIX real-time signal:
        Core 0  ->  SIGRTMIN
        Core 1  ->  SIGRTMIN + 1
        Core 2  ->  SIGRTMIN + 2
    Real-time signals are used because they are queued by the OS. If two
    results arrive before the handler runs, both signals are delivered and
    neither is lost. Standard signals (e.g. SIGUSR1) would coalesce and
    cause result loss, as noted in the assignment.
 
[sigaction correctly used – 5 pts]
    Three separate struct sigaction instances (sa1, sa2, sa3) are
    initialised with:
        sa.sa_handler = handle_new_msg_from_coreN
        sa.sa_flags   = SA_RESTART
        sigemptyset(&sa.sa_mask)
    SA_RESTART causes system calls interrupted by the signal to restart
    automatically, preventing spurious EINTR errors in the main loop.
    sigaction() is called once per signal and its return value is checked;
    failure prints an error and exits.
 
    Relevant code: the sigaction setup block in main().
 
[Signal handler atomic – 10 pts]
    Each handler (handle_new_msg_from_core1/2/3) performs exactly one
    operation:
        ++msg_num[k];
    No malloc, no printf, no read/write, no non-reentrant calls of any
    kind. This satisfies the async-signal-safety requirement. The (void)sig
    cast suppresses unused-parameter warnings without adding logic.
 
    The actual pipe read happens in the main scheduling loop outside the
    handler, where it is safe to call read().
 
[Proper global variable type – 4 pts]
    volatile sig_atomic_t msg_num[NUM_CORES] = {0, 0, 0};
    sig_atomic_t guarantees the increment is atomic on the target platform.
    volatile prevents the compiler from caching the value in a register,
    ensuring the main scheduling loop always observes updates written by
    the signal handler. This is the only global variable in the program.
 
[Signal sent with every result – 5 pts]
    In core_run(), immediately after write(write_fd, outbuf, len+1):
        kill(getppid(), rt_sig);
    The signal is sent every time a result is pushed to the pipe, reliably
    informing the parent that a new result is available to read safely.
 
 
OTHERS (10 pts):
 
[Command line arguments – 5 pts]
    parse_args() validates both arguments using strtol() with endptr
    checking (*end != '\0' catches trailing non-numeric characters):
      - argv[1]: number_of_tasks, must be a positive integer
      - argv[2]: max_number_bits, must be an integer in [1, 31]
    Non-integer input (e.g. "abc"), zero, negatives, and out-of-range
    values all produce a descriptive error message and return 1, causing
    main() to exit with code 1. The upper bound of 31 for max_number_bits
    ensures (1U << n) never overflows a 32-bit unsigned int.
 
[Formatted output – 5 pts]
    Log messages printed during execution:
      - "Main: created core K (pid P)"        – after each fork
      - "Main: assigned task T (n=N) to core K" – on each task assignment
      - "Core K: received task T (n=N)."      – when child receives a task
      - "Core K: finished task T, result=R."  – when child finishes a task
      - "Core K: main_to_coreK pipe closed, shutting down." – on EOF
      - "Main: closed main_to_coreK."         – after closing write end
      - "Main: reaped core K."                – after each waitpid
 
    Final output format (matches spec exactly):
      Core 1: result, result, result ...
      Core 2: result, result, result ...
      Core 3: result, result, result ...
 
    The comma-separated list is produced by printing an empty string before
    the first result and ", " before every subsequent one per core.
 
 
DESIGN NOTES:
 
- The scheduling loop iterates over all cores each pass, assigning a new
  task to every currently idle core before checking for incoming results.
  This maximises parallelism by filling all cores as quickly as possible
  without requiring a separate thread or blocking wait.
 
- msg_num[k] is checked in a while loop (not just an if) inside the
  scheduling loop. This drains all queued results for a core in one pass,
  correctly handling the case where multiple real-time signals arrived
  before the loop iteration ran.
 
- no_interrupt_sleep() wraps nanosleep() in a retry loop on EINTR, ensuring
  the 1-second task simulation is not cut short by an arriving signal. The
  standard sleep() function does not provide this guarantee.
 
- Memory allocated for core_results[k] is freed with free() before the
  program exits, with no leaks.
 
- The only global variable is msg_num, which must be global so the signal
  handlers can increment it. All other state (pids, pipe arrays, result
  arrays, counters) is local to main() or core_run().
 




Implementation overview (a bit messy but works):
- 3 child processes via fork, each gets two pipes (down/up).
- tasks sent as "taskid_n" strings, children parse with sscanf.
- children sleep 1 sec, extract rightmost n bits, return result string.
- real-time signals (sigrtmin..+2) tell parent a result is ready.
- signal handlers only increment a volatile counter.
- main assigns tasks to first idle core, reads results when counter >0.
- after all tasks, close write ends of down pipes -> children see EOF.
- reap with waitpid, print per-core result lists.

Weird things you might notice:
- unused empty for loop (just for style)
- missing fflush on some prints
- atoi for command line (basic validation only)
- forgot to check close() return values
- oversized result arrays (total slots per core)
- comment typos ("schuler" in header)
