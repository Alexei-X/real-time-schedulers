#include "Schedulers.h"
#include "../utils/utils.h"
#include <stdio.h>

Job *rate_monotonic(Job **jobs, int n_jobs, int *job_index) {
    if (n_jobs == 0) return NULL;
    Job *current_min = jobs[0];
    int min_index = 0;
    for (int i = 1; i < n_jobs; i++) {
        if (jobs[i]->period < current_min->period) {
            current_min = jobs[i];
            min_index = i;
        }
    }
    *job_index = min_index;
    return current_min;
}

Job *deadline_monotonic(Job **jobs, int n_jobs, int *job_index) {
    if (n_jobs == 0) return NULL;
    Job *current_min = jobs[0];
    int min_val = current_min->abs_deadline - current_min->release_time;
    int min_index = 0;
    for (int i = 1; i < n_jobs; i++) {
        int rel_deadline = jobs[i]->abs_deadline - jobs[i]->release_time;
        if (rel_deadline < min_val) {
            current_min = jobs[i];
            min_val = rel_deadline;
            min_index = i;
        }
    }
    *job_index = min_index;
    return current_min;
}

Job *earliest_deadline_first(Job **jobs, int n_jobs, int *job_index) {
    if (n_jobs == 0) return NULL;
    Job *current_min = jobs[0];
    int min_index = 0;
    for (int i = 1; i < n_jobs; i++) {
        if (jobs[i]->abs_deadline < current_min->abs_deadline) {
            current_min = jobs[i];
            min_index = i;
        }
    }
    *job_index = min_index;
    return current_min;
}

bool check_for_missed_jobs(Job **jobs, int n_jobs, int time) {
    int seen_jobs = 0;
    for (int i = 0; seen_jobs < n_jobs; i++) {
        if (jobs[i] == NULL)  {
            continue;
        }
        if (is_deadline_missed(jobs[i], time)) {
            printf("Job missed is ");
            print_job(jobs[i]);
            return true;
        }
        seen_jobs++;
    }
    return false;
}

int compute_lambda_n(TaskSet *taskset) {
    int lambda = 0;
    for (int i = 0; i < taskset->n_tasks; i++) {
        lambda += taskset->tasks[i]->wcet;
    }
    printf("Initial lambda : %d\n", lambda);
    while (true) {
        int prev_lambda = lambda;
        lambda = 0;
        for (int i = 0; i < taskset->n_tasks; i++) {
            float ratio = (float)prev_lambda / (float)taskset->tasks[i]->period;
            lambda += ceil(ratio)*taskset->tasks[i]->wcet;
        }
        if (lambda == prev_lambda) break;
    }
    return lambda;
}

int compute_D_max(TaskSet *taskset) {
    int current_max = taskset->tasks[0]->deadline;
    for (int i = 1; i < taskset->n_tasks; i++) {
        if (taskset->tasks[i]->deadline > current_max) {
            current_max = taskset->tasks[i]->deadline;
        }
    }
    return current_max;
}

int compute_feas_as_con(TaskSet *taskset) {
    int hyperperiod = compute_hyperperiod(taskset);
    printf("Hyperperiod P = %d\n", hyperperiod);
    int Omax = taskset->tasks[0]->offset;
    for (int i = 1; i < taskset->n_tasks; i++) {
        if (taskset->tasks[i]->offset > Omax) {
            Omax = taskset->tasks[i]->offset;
        }
    }
    return Omax + 2*hyperperiod;
}

int compute_t_max(TaskSet *taskset) {
    int taskset_type = determine_type_taskset(taskset);
    int feas_int = 0;
    switch (taskset_type) {
        case SY_CON:
            feas_int = compute_D_max(taskset);
            break;
        case SY_IMP:
            feas_int = compute_D_max(taskset);
            break;
        case SY_ARB:
            feas_int = compute_lambda_n(taskset);
            break;
        case AS_CON:
            feas_int = compute_feas_as_con(taskset);
            break;
    }
    printf("Time of simulation : %d\n", feas_int);
    return feas_int;
}

int schedule_tasks(enum Scheduling sch, TaskSet *taskset) {
    int t_max = compute_t_max(taskset);
    int final_schedule[taskset->n_tasks];
    int n_jobs = 0;
    Job **current_jobs = (Job**) malloc(MAX_N_JOBS * sizeof(Job*));
    Job *executing_job = NULL;
    int exec_job_idx;
    if (current_jobs == NULL) {
        fprintf(stderr, "Error allocating memory for jobs.");
        exit(5);
    }
    for (int ts = 0; ts < t_max; ts++) {
        printf("\n*********** ITERATION : %d **************\n", ts);
        if(check_for_missed_jobs(current_jobs, n_jobs, ts)) return 4;
        for (int task_idx = 0; task_idx < taskset->n_tasks; task_idx++) {
            Job *potential_job = release_job(taskset->tasks[task_idx], ts);
            if (potential_job != NULL) {
                current_jobs[n_jobs++] = potential_job;
            }
        }
        print_current_jobs(current_jobs, n_jobs, ts);
        if (executing_job != NULL) {
            printf("Executing Job : ");
            print_job(executing_job);
            if(schedule(executing_job, 1)) {
                printf("Current job finished at ts : %d\n", ts);
                delete_and_shift(current_jobs, exec_job_idx, n_jobs);
                n_jobs--;
                executing_job = NULL;
            }
        }
        
        switch (sch) {
            case RM:
                executing_job = rate_monotonic(current_jobs, n_jobs, &exec_job_idx);
                break;
            case DM:
                executing_job = deadline_monotonic(current_jobs, n_jobs, &exec_job_idx);
                break;
            case EDF:
                executing_job = earliest_deadline_first(current_jobs, n_jobs, &exec_job_idx);
                break;
        }
    }
    return 0;
}

int schedule_system(MultiProcessorDS *system, enum Scheduling sch) {
    int n_cpus = system->n_cpus;
    Processor **processors = system->processors;
    for (int i = 0; i < n_cpus; i++) {
        printf("Scheduling processor n°%d\n", processors[i]->id);
        int res = schedule_tasks(sch, processors[i]->taskset);
        if (res != 0) return res;
    }
    return 0;
}
