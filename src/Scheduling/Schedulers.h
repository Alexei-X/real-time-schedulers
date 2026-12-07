#ifndef SCHEDULERS_H
#define SCHEDULERS_H

#include "../Task/Task.h"
#include "../Processor/Processor.h"
#include <stdlib.h>
#include <math.h>

#define MAX_N_JOBS 1000

enum Scheduling {
    RM,
    DM,
    EDF
};

enum Heuristic {
    FF,
    BF,
    NF,
    WF
};

enum Sorting {
    DU,
    IU
};

Job *rate_monotonic(Job **jobs, int n_jobs, int *job_index);
Job *deadline_monotonic(Job **jobs, int n_jobs, int *job_index);
Job *earliest_deadline_first(Job **jobs, int n_jobs, int *job_index);
bool check_for_missed_jobs(Job **jobs, int n_jobs, int time);
int compute_lambda_n(TaskSet *taskset);
int compute_feas_as_con(TaskSet *taskset);

int schedule_tasks(enum Scheduling sch, TaskSet *taskset);
int schedule_system(MultiProcessorDS *system, enum Scheduling sch);

#endif // SCHEDULERS_H
