#ifndef JOB_H
#define JOB_H

#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

typedef struct Job {
    int task_id;
    int release_time;
    int abs_deadline;
    int duration;
    int exec_time;
    int period;
} Job;

bool is_deadline_missed(Job *job, int time);
bool schedule(Job *job, int time);
void print_job(Job *job);
void print_current_jobs(Job **jobs, int n_jobs, int time);
void delete_and_shift(Job **jobs, int job_to_del, int n_jobs);

#endif // JOB_H
