#ifndef JOB_H
#define JOB_H

#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

/**
 * @brief Represents one job
 */
typedef struct Job {
    int task_id;      ///< Id of the task that released this job
    int release_time; ///< Release time of the job
    int abs_deadline; ///< Absolute deadline of the job
    int duration;     ///< Duration of the job
    int exec_time;    ///< Current execution time
    int period;       ///< Period of the job
} Job;

/**
 * @brief Determines whether a job missed its deadline.
 * 
 * @param job  A pointer to a job.
 * @param time The current simulation time.
 *
 * @return true when the deadline has been missed.
 */
bool is_deadline_missed(Job *job, int time);

/**
 * @brief Adds execution time to a job.
 *
 * @param job  A pointer to a job.
 * @param time The amount of execution time to add.
 *
 * @return true if the execution time exceeded the duration of the job.
 */
bool schedule(Job *job, int time);

/**
 * @brief Prints a job and its parameters.
 *
 * @param job A pointer to a job.
 */
void print_job(Job *job);

/**
 * @brief Prints current jobs in simulation.
 *
 * @param jobs   A pointer to an array of jobs.
 * @param n_jobs The number of jobs.
 * @param time   The current simulation time.
 */
void print_current_jobs(Job **jobs, int n_jobs, int time);

/**
 * @brief Removes and frees a job, then shifts the remaining pointers left.
 *
 * @param jobs       A pointer to an array of jobs.
 * @param job_to_del Index of the job to delete.
 * @param n_jobs     The number of jobs.
 */
void delete_and_shift(Job **jobs, int job_to_del, int n_jobs);

#endif // JOB_H
