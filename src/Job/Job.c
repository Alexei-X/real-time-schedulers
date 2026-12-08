#include "Job.h"
#include <stdio.h>

bool is_deadline_missed(Job *job, int time) {
    return (time > job->abs_deadline);
}

bool schedule(Job *job, int time) {
    job->exec_time += time;
    return (job->exec_time >= job->duration);
}

void print_job(Job *job) {
    printf("Job : \n");
    printf("Associated task : %d | ", job->task_id);
    printf(" duration : %d | ", job->duration);
    printf(" release time : %d | ", job->release_time);
    printf(" absolute deadline : %d | ", job->abs_deadline);
    printf(" execution time : %d | ", job->exec_time);
    printf(" period : %d\n", job->period);
}

void print_current_jobs(Job **jobs, int n_jobs, int time) {
    printf("-------------------------------\n");
    printf("Currently %d jobs at time %d : \n", n_jobs, time);
    int seen_jobs = 0;
    for (int i = 0; seen_jobs < n_jobs; i++) {
        if (jobs[i] == NULL) continue;
        print_job(jobs[i]);
        seen_jobs++;
    }
    printf("-------------------------------\n");
}

void delete_and_shift(Job **jobs, int job_to_del, int n_jobs) {
    Job *job_to_free = jobs[job_to_del];
    free(job_to_free);
    // Left-shift surviving pointers and clear the trailing slot.
    jobs[job_to_del] = NULL;
    for (int i = job_to_del+1; i < n_jobs; i++) {
        jobs[i-1] = jobs[i];
        jobs[i] = NULL;
    }
}