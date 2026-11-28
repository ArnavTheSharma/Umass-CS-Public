#include "scheduler.h"

volatile sig_atomic_t msg_num[NUM_CORES] = {0, 0, 0};

void no_interrupt_sleep(int sec)
{
    struct timespec req, rem;
    req.tv_sec  = sec;
    req.tv_nsec = 0;
    while (nanosleep(&req, &rem) == -1)
        if (errno == EINTR)
            req = rem;
}

void handle_new_msg_from_core1(int sig) { (void)sig; ++msg_num[0]; }
void handle_new_msg_from_core2(int sig) { (void)sig; ++msg_num[1]; }
void handle_new_msg_from_core3(int sig) { (void)sig; ++msg_num[2]; }

void core_run(int core_id, int read_fd, int write_fd, int rt_sig)
{
    char buf[MSG_SIZE];

    while (1) {
        ssize_t r = read(read_fd, buf, MSG_SIZE - 1);

        if (r == 0) {
            printf("Core %d: main_to_core%d pipe closed, shutting down.\n",
                   core_id + 1, core_id + 1);
            fflush(stdout);
            break;
        }

        if (r == -1) {
            if (errno != EINTR) perror("core read");
            continue;
        }

        buf[r] = '\0';

        int task_id, n;
        if (sscanf(buf, "%d_%d", &task_id, &n) != 2) {
            fprintf(stderr, "Core %d: invalid message\n", core_id + 1);
            continue;
        }

        printf("Core %d: received task %d (n=%d).\n", core_id + 1, task_id, n);
        fflush(stdout);

        no_interrupt_sleep(1);

        int result = (n == 0) ? 0 : task_id & ((1U << n) - 1);

        char outbuf[MSG_SIZE];
        int len = snprintf(outbuf, MSG_SIZE, "%d", result);
        if (write(write_fd, outbuf, len + 1) == -1) {
            perror("core write");
            break;
        }

        kill(getppid(), rt_sig);

        printf("Core %d: finished task %d, result=%d.\n",
               core_id + 1, task_id, result);
        fflush(stdout);
    }

    close(read_fd);
    close(write_fd);
}

int parse_args(int argc, char **argv, int *number_of_tasks, int *max_number_bits)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <number_of_tasks> <max_number_bits>\n", argv[0]);
        return 1;
    }

    char *end;
    long v = strtol(argv[1], &end, 10);
    if (*end != '\0' || v <= 0) {
        fprintf(stderr, "Invalid number_of_tasks\n");
        return 1;
    }
    *number_of_tasks = (int)v;

    v = strtol(argv[2], &end, 10);
    if (*end != '\0' || v <= 0 || v > 31) {
        fprintf(stderr, "Invalid max_number_bits (1..31)\n");
        return 1;
    }
    *max_number_bits = (int)v;
    return 0;
}

int main(int argc, char **argv)
{
    int number_of_tasks, max_number_bits;
    if (parse_args(argc, argv, &number_of_tasks, &max_number_bits) != 0)
        return 1;

    srand(time(NULL));

    int main_to_core[NUM_CORES][2];
    int core_to_main[NUM_CORES][2];
    pid_t pids[NUM_CORES];
    int rt_sigs[NUM_CORES];
    rt_sigs[0] = SIGRTMIN;
    rt_sigs[1] = SIGRTMIN + 1;
    rt_sigs[2] = SIGRTMIN + 2;

    for (int k = 0; k < NUM_CORES; k++) {

        if (pipe(main_to_core[k]) == -1 || pipe(core_to_main[k]) == -1) {
            perror("pipe"); return 1;
        }

        pid_t pid = fork();
        if (pid == -1) { perror("fork"); return 1; }

        if (pid == 0) {
            /* close unused ends of this core's pipes */
            close(main_to_core[k][1]);
            close(core_to_main[k][0]);

            /* close ALL ends of every other core's pipes */
            for (int j = 0; j < k; j++) {
                close(main_to_core[j][0]);
                close(main_to_core[j][1]);
                close(core_to_main[j][0]);
                close(core_to_main[j][1]);
            }

            core_run(k, main_to_core[k][0], core_to_main[k][1], rt_sigs[k]);
            exit(0);
        }

        /* parent only */
        pids[k] = pid;
        printf("Main: created core %d (pid %d).\n", k + 1, pid);
        fflush(stdout);
    }

    /* parent closes unused ends */
    for (int k = 0; k < NUM_CORES; k++) {
        close(main_to_core[k][0]);
        close(core_to_main[k][1]);
    }

    /* register real-time signal handlers */
    struct sigaction sa1 = {0};
    sa1.sa_handler = handle_new_msg_from_core1;
    sigemptyset(&sa1.sa_mask);
    sa1.sa_flags = SA_RESTART;
    if (sigaction(rt_sigs[0], &sa1, NULL) == -1) { perror("sigaction"); return 1; }

    struct sigaction sa2 = {0};
    sa2.sa_handler = handle_new_msg_from_core2;
    sigemptyset(&sa2.sa_mask);
    sa2.sa_flags = SA_RESTART;
    if (sigaction(rt_sigs[1], &sa2, NULL) == -1) { perror("sigaction"); return 1; }

    struct sigaction sa3 = {0};
    sa3.sa_handler = handle_new_msg_from_core3;
    sigemptyset(&sa3.sa_mask);
    sa3.sa_flags = SA_RESTART;
    if (sigaction(rt_sigs[2], &sa3, NULL) == -1) { perror("sigaction"); return 1; }

    int next_task = 0;
    int completed = 0;
    int core_idle[NUM_CORES] = {1, 1, 1};

    int *core_results[NUM_CORES];
    int  core_count[NUM_CORES] = {0};
    for (int k = 0; k < NUM_CORES; k++)
        core_results[k] = malloc(sizeof(int) * number_of_tasks);

    while (completed < number_of_tasks) {

        /* assign tasks to all idle cores */
        for (int k = 0; k < NUM_CORES; k++) {
            if (core_idle[k] && next_task < number_of_tasks) {
                int n = rand() % max_number_bits + 1;
                char buf[MSG_SIZE];
                int len = snprintf(buf, MSG_SIZE, "%d_%d", next_task, n);
                if (write(main_to_core[k][1], buf, len + 1) == -1)
                    perror("write task");
                else {
                    printf("Main: assigned task %d (n=%d) to core %d.\n",
                           next_task, n, k + 1);
                    fflush(stdout);
                }
                core_idle[k] = 0;
                next_task++;
            }
        }

        /* process incoming results */
        for (int k = 0; k < NUM_CORES; k++) {
            while (msg_num[k] > 0) {
                char buf[MSG_SIZE];
                ssize_t r = read(core_to_main[k][0], buf, MSG_SIZE - 1);
                if (r <= 0) {
                    if (r == -1 && errno != EINTR) perror("read result");
                    break;
                }
                buf[r] = '\0';
                int result = atoi(buf);
                core_results[k][core_count[k]++] = result;
                completed++;
                core_idle[k] = 1;
                msg_num[k]--;
            }
        }
    }

    /* close write ends — signals EOF to children */
    for (int k = 0; k < NUM_CORES; k++) {
        close(main_to_core[k][1]);
        printf("Main: closed main_to_core%d.\n", k + 1);
        fflush(stdout);
    }

    /* reap children */
    for (int k = 0; k < NUM_CORES; k++) {
        waitpid(pids[k], NULL, 0);
        close(core_to_main[k][0]);
        printf("Main: reaped core %d.\n", k + 1);
        fflush(stdout);
    }

    /* print final results */
    for (int k = 0; k < NUM_CORES; k++) {
        printf("Core %d:", k + 1);
        for (int i = 0; i < core_count[k]; i++)
            printf("%s %d", (i == 0 ? "" : ","), core_results[k][i]);
        printf("\n");
    }

    for (int k = 0; k < NUM_CORES; k++)
        free(core_results[k]);

    return 0;
}
