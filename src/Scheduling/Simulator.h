#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Schedulers.h"

/**
 * @brief Checks if a job missed its deadline in an array of jobs.
 *
 * @param jobs   A pointer to the array of jobs.
 * @param n_jobs The number of jobs.
 * @param time   The current simulation time.
 *
 * @return true if a job missed its deadline, false otherwise.
 */
bool check_for_missed_jobs(Job **jobs, int n_jobs, int time);

/**
 * @brief Checks with different conditions if the taskset is schedulable or not, 
 *        without having to simulate the execution. Also checks if the combination
 *        taskset/scheduling is supported. 
 *
 * @param taskset A pointer to the taskset.
 * @param sch     The scheduling used.
 *
 * @return 0 if taskset schedulable.
 *         1 if taskset not schedulable.
 *         2 if combination not supported.
 *         -1 if simulation needs to be run.
 */
int check_schedulability_and_support(TaskSet *taskset, int sch);

/**
 * @brief Check for necessary and/or sufficient conditions to determine if taskset is 
 *        schedulable, if it doesn't suffice, runs the simulation on the taskset.
 *
 * @param sch     The scheduling used.
 * @param taskset A pointer to the taskset.
 *
 * @return 0 if taskset schedulable.
 *         2 if taskset/scheduling combination not supported.
 *         3 if taskset not schedulable and determined without simulation.
 *         4 if taskset not schedulable and determined through simulation.
 */
int schedule_tasks(int sch, TaskSet *taskset);

/**
 * @brief Schedules a whole system of multiple processors by scheduling each processor taskset.
 *
 * @param system A pointer to the system of multiple processors.
 * @param sch    The scheduling used.
 *
 * @return 0 if system schedulable.
 *         2 if taskset/scheduling combination not supported.
 *         3 if system not schedulable and determined without simulation.
 *         4 if system not schedulable and determined through simulation.
 */
int schedule_system(MultiProcessorDS *system, int sch);

#endif // SIMULATOR_H