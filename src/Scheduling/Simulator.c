#include "Simulator.h"
#include <stdio.h>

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

int check_schedulability_and_support(TaskSet *taskset, int sch) {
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

int schedule_tasks(int sch, TaskSet *taskset) {
    if (taskset->n_tasks == 0) return 0;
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
        if(check_for_missed_jobs(current_jobs, n_jobs, ts)) {
            for (int i = 0; i < n_jobs; i++) free(current_jobs[i]);
            free(current_jobs);
            free(task_priority);
            return 4;
        }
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
                //printf("Current job finished at ts : %d\n", ts);
                delete_and_shift(current_jobs, exec_job_idx, n_jobs);
                n_jobs--;
                executing_job = NULL;
            }
        }
    }
    for (int i = 0; i < n_jobs; i++) free(current_jobs[i]);
    free(current_jobs);
    free(task_priority);
    return 0;
}

int schedule_system(MultiProcessorDS *system, int sch) {
    int n_cpus = system->n_cpus;
    Processor **processors = system->processors;
    for (int i = 0; i < n_cpus; i++) {
        printf("Scheduling processor n°%d\n", processors[i]->id);
        int res = schedule_tasks(sch, processors[i]->taskset);
        if (res != 0) return res;
    }
    return 0;
}
