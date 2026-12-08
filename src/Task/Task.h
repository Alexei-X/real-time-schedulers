#ifndef TASK_H
#define TASK_H

#include "../Job/Job.h"

#define MAX_TASKS 20

typedef struct Task {
    int id;
    int offset;
    int wcet;
    int deadline;
    int period;
} Task;

typedef struct TaskSet {
    int n_tasks;
    Task **tasks;
} TaskSet;

enum TypeSet {
    AS_ARB,
    AS_CON,
    AS_IMP,
    SY_ARB,
    SY_CON,
    SY_IMP
};

TaskSet *create_taskset(char *task_file);
TaskSet *init_empty_taskset();
bool add_task(TaskSet *taskset, Task *task);
Task *create_task(int id, int offset, int wcet, int deadline, int period);
Job *release_job(Task *task, int arrival_time);

int determine_type_taskset(TaskSet *taskset);
double task_utilization(Task *task);
double total_util(TaskSet *taskset);

void print_task(Task *task);
void print_taskset(TaskSet *taskset);

#endif // TASK_H
