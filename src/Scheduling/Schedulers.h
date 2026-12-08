#ifndef SCHEDULERS_H
#define SCHEDULERS_H 
#include "../Task/Task.h"
#include "../Processor/Processor.h"
#include "../enums/enums.h"
#include <stdlib.h>
#include <math.h>

#define MAX_N_JOBS 1000

/**
 * @brief Assigns the priorities to a set of task following Rate Monotonic Scheduling.
 *
 * @param taskset    A pointer to the taskset to schedule.
 * @param priorities The array storing the priorities (by task id), in decreasing order.
 */
void rate_monotonic_tasks(TaskSet *taskset, int *priorities);

/**
 * @brief Given a set of jobs, returns the one with the highest priority following a given array of priorities.
 *
 * @param jobs       A pointer to the array of jobs.
 * @param n_jobs     The number of jobs.
 * @param job_index  A pointer to the value of the index of the highest priority job.
 * @param priorities The array storing the priorities.
 * @param n_tasks    The number of tasks.
 *
 * @return The job with the highest priority.
 */
Job *rate_monotonic(Job **jobs, int n_jobs, int *job_index, int *priorities, int n_tasks);

/**
 * @brief Assigns the priorities to a set of task following Deadline Monotonic Scheduling.
 *
 * @param taskset    A pointer to the taskset to schedule.
 * @param priorities The array storing the priorities (by task id), in decreasing order.
 */
void deadline_monotonic_tasks(TaskSet *taskset, int *priorities);

/**
 * @brief Given a set of jobs, returns the one with the highest priority following a given array of priorities.
 *
 * @param jobs       A pointer to the array of jobs.
 * @param n_jobs     The number of jobs.
 * @param job_index  A pointer to the value of the index of the highest priority job.
 * @param priorities The array storing the priorities.
 * @param n_tasks    The number of tasks.
 *
 * @return The job with the highest priority.
 */
Job *deadline_monotonic(Job **jobs, int n_jobs, int *job_index, int *priorities, int n_tasks);

/**
 * @brief Given a set of jobs, returns the one with the highest priority following EDF scheduling.
 *
 * @param jobs       A pointer to the array of jobs.
 * @param n_jobs     The number of jobs.
 * @param job_index  A pointer to the value of the index of the highest priority job.
 *
 * @return The job with the highest priority.
 */
Job *earliest_deadline_first(Job **jobs, int n_jobs, int *job_index);

/**
 * @brief Computes the value lambda_n and L (in theorem 40 and corollary 59 of Curriculum Guide) for a given taskset.
 *
 * @param taskset A pointer to the taskset.
 *
 * @return The value of lambda_n and L.
 */
int compute_lambda_n_L(TaskSet *taskset);

/**
 * @brief Computes the feasibility interval for synchronous constrained deadline tasks for FTP schedulers (Corollary 32 in Curriculum Guide).
 *
 * @param taskset A pointer to the taskset.
 *
 * @return The feasibility interval for the taskset.
 */
int compute_D_max(TaskSet *taskset);

/**
 * @brief Computes the feasibility interval for asynchronous constrained deadline systems for FTP schedulers (Corollary 56 of Curriculum Guide).
 *
 * @param taskset A pointer to the taskset.
 * @param priority The array of priorities assigned by the FTP scheduler.
 *
 * @return The feasibility interval for the taskset.
 */
int compute_feas_as_con(TaskSet *taskset, int *priority);

/**
 * @brief Computes the time for the simulation based on the combination taskset/scheduling.
 *
 * @param taskset  A pointer to the taskset.
 * @param priority The array of priorities assigned by the FTP scheduler.
 * @param sch      The scheduling algorithm used.
 *
 * @return The time over which the simulation has to execute.
 */
int compute_t_max(TaskSet *taskset, int *priority, int sch);

/**
 * @brief Checks that no response time of the first jobs of the tasks are greated than their deadlines. 
 * 
 * @param taskset A pointer to the taskset.
 *
 * @return 1 if a response time is greater than the deadline of the task, 0 otherwise.
 */
int check_response_times(TaskSet *taskset);

#endif // SCHEDULERS_H
