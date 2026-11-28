#ifndef SCHEDULER_H
#define SCHEDULER_H
 
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
 
#define NUM_CORES 3
#define MSG_SIZE  64
 
void no_interrupt_sleep(int sec);
 
void handle_new_msg_from_core1(int sig);
void handle_new_msg_from_core2(int sig);
void handle_new_msg_from_core3(int sig);
 
void core_run(int core_id, int read_fd, int write_fd, int rt_sig);
 
int parse_args(int argc, char **argv, int *number_of_tasks, int *max_number_bits);
 
#endif
 
