#include "Schedulers.h"
#include "../utils/utils.h"
#include <stdio.h>

/*
        Rate Monotonic Algorithms 
*/
void rate_monotonic_tasks(TaskSet *taskset, int *priorities) {
    for (int i = 0; i < taskset->n_tasks; i++) {
        priorities[i] = taskset->tasks[i]->id;
    }
    for (int i = 1; i < taskset->n_tasks; i++) {
        int key = priorities[i];
        Task *key_task = taskset->tasks[i];
        int j = i - 1;
        while (j >= 0 && taskset->tasks[j]->period > key_task->period) {
            priorities[j+1] = priorities[j];
            j--;
        }
        priorities[j+1] = key;
    }
    printf("Priorities : ");
    for (int i = 0; i < taskset->n_tasks; i++) printf("%d ", priorities[i]);
    printf("\n");
}

Job *rate_monotonic(Job **jobs, int n_jobs, int *job_index, int *priorities, int n_tasks) {
    if (n_jobs == 0) return NULL;
    int priority_i = 0;
    while (priority_i < n_tasks) {
        for (int i = 0; i < n_jobs; i++) {
            if (jobs[i]->task_id == priorities[priority_i]) {
                *job_index = i;
                return jobs[i];
            }
        }
        priority_i++;
    }
    return NULL;
}

/*
        Deadline Monotonic Algorithms 
*/
void deadline_monotonic_tasks(TaskSet *taskset, int *priorities) {
    for (int i = 0; i < taskset->n_tasks; i++) {
        priorities[i] = taskset->tasks[i]->id;
    }
    for (int i = 1; i < taskset->n_tasks; i++) {
        int key = priorities[i];
        Task *key_task = taskset->tasks[i];
        int j = i - 1;
        while (j >= 0 && taskset->tasks[j]->deadline > key_task->deadline) {
            priorities[j+1] = priorities[j];
            j--;
        }
        priorities[j+1] = key;
    }
    printf("Priorities : ");
    for (int i = 0; i < taskset->n_tasks; i++) printf("%d ", priorities[i]);
    printf("\n");
}

Job *deadline_monotonic(Job **jobs, int n_jobs, int *job_index, int *priorities, int n_tasks) {
    if (n_jobs == 0) return NULL;
    int priority_i = 0;
    while (priority_i < n_tasks) {
        for (int i = 0; i < n_jobs; i++) {
            if (jobs[i]->task_id == priorities[priority_i]) {
                *job_index = i;
                return jobs[i];
            }
        }
        priority_i++;
    }
    return NULL;

}

/*
        Earliest Deadline First Algorithm
*/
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

/*
        Computation of Feasibility Interval Algorithms
*/

int compute_lambda_n_L(TaskSet *taskset) {
    int lambda_L = 0;
    for (int i = 0; i < taskset->n_tasks; i++) {
        lambda_L += taskset->tasks[i]->wcet;
    }
    printf("Initial lambda : %d\n", lambda_L);
    while (true) {
        int prev_lambda_L = lambda_L;
        lambda_L = 0;
        for (int i = 0; i < taskset->n_tasks; i++) {
            float ratio = (float)prev_lambda_L / (float)taskset->tasks[i]->period;
            lambda_L += ceil(ratio)*taskset->tasks[i]->wcet;
        }
        if (lambda_L == prev_lambda_L) break;
    }
    return lambda_L;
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



int compute_feas_as_con(TaskSet *taskset, int *priority) {
    int hyperperiod = compute_hyperperiod(taskset);
    printf("Hyperperiod : %d\n", hyperperiod);
    int n_tasks = taskset->n_tasks;
    // Orders tasks by decreasing priority
    Task* tasks[n_tasks];
    for (int priority_i = 0; priority_i < n_tasks; priority_i++) {
        for (int i = 0; i < n_tasks; i++) {
            if (taskset->tasks[i]->id == priority[priority_i]) {
                tasks[priority_i] = taskset->tasks[i];
                break;
            }
        }
    }
    // Computes Sn (theorem 45 in Curriculum Guide)
    int S = tasks[0]->offset;
    for (int i = 1; i < n_tasks; i++) {
        int prev_S = S;
        double ratio = (float) diff_plus(prev_S, tasks[i]->offset) / (float) tasks[i]->period;
        S = tasks[i]->offset + ceil(ratio) * tasks[i]->period;
    }
    return hyperperiod + S;
}

int compute_feas_as_arb_edf(TaskSet *taskset) {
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

int compute_t_max(TaskSet *taskset, int *priority, int sch) {
    int taskset_type = determine_type_taskset(taskset);
    int feas_int = 0;
    switch (taskset_type) {
        case SY_CON:
            // Feasibility interval for synchronous constrained deadline for FTP (Corollary 32 in Curriculum Guide)
            if (sch == DM || sch == RM) feas_int = compute_D_max(taskset); 
            // Feasibility interval for synchronous constrained deadline for FJP (Corollary 59 in Curriculum Guide)
            if (sch == EDF) feas_int = compute_lambda_n_L(taskset);
            break;
        case SY_IMP:
            // Feasibility interval for synchronous implicit deadline for FTP (Corollary 32 in Curriculum Guide)
            if (sch == DM || sch == RM) feas_int = compute_D_max(taskset);
            // Feasibility interval for synchronous implicit deadline for FJP (Corollary 59 in Curriculum Guide)
            if (sch == EDF) feas_int = compute_lambda_n_L(taskset);
            break;
        case SY_ARB:
            // Feasibility interval for synchronous arbitrary deadline for FTP (Theorem 40 in Curriculum Guide)
            // and feasibility interval for synchronous arbitrary deadline for FJP (Corollary 59 in Curriculum Guide)
            // Note that lambda_n and L are the same value
            if (sch == DM || sch == RM || sch == EDF) feas_int = compute_lambda_n_L(taskset);
            break;
        case AS_CON:
            // Feasibility interval for asynchronous constrained deadline for FTP (Corollary 46 in Curriculum Guide)
            if (sch == DM || sch == RM) feas_int = compute_feas_as_con(taskset, priority);
            // Feasibility interval for asynchronous constrained deadline for DJP (Corollary 63 in Curriculum Guide)
            if (sch == EDF) feas_int = compute_feas_as_arb_edf(taskset);
            break;
        case AS_IMP:
            // Feasibility interval for asynchronous implicit deadline for FTP (Corollary 46 in Curriculum Guide)
            if (sch == DM || sch == RM) feas_int = compute_feas_as_con(taskset, priority);
            // Feasibility interval for asynchronous implicit deadline for DJP (Corollary 63 in Curriculum Guide)
            if (sch == EDF) feas_int = compute_feas_as_arb_edf(taskset);
            break;
        case AS_ARB:
            // Feasibility interval for asynchronous arbitrary deadline for FJP (Corollary 63 in Curriculum Guide)
            if (sch == EDF) feas_int = compute_feas_as_arb_edf(taskset);
            break;
    }
    printf("Time of simulation : %d\n", feas_int);
    return feas_int;
}

int check_response_times(TaskSet *taskset) {
    int n_tasks = taskset->n_tasks;
    Task **tasks = taskset->tasks;
    for (int i = 0; i < n_tasks; i++) {
        int w = 0;
        while (true) {
            int prev_w = w;
            w = tasks[i]->wcet;
            for (int j = 0; j < i; j++) {
                float ratio = (float) prev_w / (float) tasks[j]->period;
                w += ceil(ratio)*tasks[j]->wcet;
            }
            if (w == prev_w) break;
        }
        if (w > tasks[i]->deadline) return 1;
    }
    return 0;
}
