#include "Schedulers.h"
#include "../utils/utils.h"
#include <stdio.h>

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

int diff_plus(int a, int b) {
    int diff = a - b;
    if (diff < 0) return 0;
    return diff;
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

int compute_t_max(TaskSet *taskset, int *priority, enum Scheduling sch) {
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
    int w = 0;
    for (int i = 0; i < n_tasks; i++) {
        w = tasks[i]->wcet;
        while (true) {
            int prev_w = w;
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

int check_schedulability_and_support(TaskSet *taskset, enum Scheduling sch) {
    // Necessary condition (utilization <= 1)
    double taskset_util = total_util(taskset);
    if (taskset_util > 1.0) return 1; // Necessary condition not met (Lemma 14 in Curriculum Guide)
    int type = determine_type_taskset(taskset);
    if (type == SY_IMP && sch == EDF) return 0; // Also a sufficient condition for EDF (Theorem 53 in Curriculum Guide)
    if (type == SY_IMP && taskset_util <= 0.69 && sch == RM) return 0; // Sufficient condition for RM (Corollary 34 in Curriculum Guide)
    if (type == SY_CON && (sch == RM || sch == DM)) return check_response_times(taskset);
    if (type == AS_ARB && (sch == RM || sch == DM)) return 2; // Not discussed in Curriculum Guide

    return -1; // Have to run the simulation 
}

int schedule_tasks(enum Scheduling sch, TaskSet *taskset) {
    int check = check_schedulability_and_support(taskset, sch);
    if (check == 0) {
        printf("Necessary and Sufficient condition met. System is schedulable.\n");
        return 0;
    } else if (check == 1) {
        fprintf(stderr, "Necessary condition not met. System not schedulable.\n");
        return 3;
    } else if (check == 2) {
        fprintf(stderr, "This combination is not supported.");
        return 2;
    }
    int *task_priority = calloc(taskset->n_tasks, sizeof(int));
    int final_schedule[taskset->n_tasks];
    if (sch == RM) rate_monotonic_tasks(taskset, task_priority);
    if (sch == DM) deadline_monotonic_tasks(taskset, task_priority);
    int t_max = compute_t_max(taskset, task_priority, sch);
    int n_jobs = 0;
    Job **current_jobs = (Job**) malloc(MAX_N_JOBS * sizeof(Job*));
    Job *executing_job = NULL;
    int exec_job_idx;
    if (current_jobs == NULL) {
        fprintf(stderr, "Error allocating memory for jobs.");
        exit(5);
    }
    for (int ts = 0; ts < t_max; ts++) {
        //printf("\n*********** ITERATION : %d **************\n", ts);
        if(check_for_missed_jobs(current_jobs, n_jobs, ts)) return 4;
        for (int task_idx = 0; task_idx < taskset->n_tasks; task_idx++) {
            Job *potential_job = release_job(taskset->tasks[task_idx], ts);
            if (potential_job != NULL) {
                current_jobs[n_jobs++] = potential_job;
            }
        }
        //print_current_jobs(current_jobs, n_jobs, ts);
        
        switch (sch) {
            case RM:
                executing_job = rate_monotonic(current_jobs, n_jobs, &exec_job_idx, task_priority, taskset->n_tasks);
                break;
            case DM:
                executing_job = deadline_monotonic(current_jobs, n_jobs, &exec_job_idx, task_priority, taskset->n_tasks);
                break;
            case EDF:
                executing_job = earliest_deadline_first(current_jobs, n_jobs, &exec_job_idx);
                break;
        }
        if (executing_job != NULL) {
            //printf("Executing Job : ");
            //print_job(executing_job);
            if(schedule(executing_job, 1)) {
                printf("Current job finished at ts : %d\n", ts);
                delete_and_shift(current_jobs, exec_job_idx, n_jobs);
                n_jobs--;
                executing_job = NULL;
            }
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