#ifndef PARTITIONER_H
#define PARTITIONER_H

#include "../Scheduling/Schedulers.h"
#include "../Processor/Processor.h"
#include "../utils/utils.h"

/**
 * @brief Sorts the tasks in decreased utilization order.
 *
 * @param taskset A pointer to the taskset over which the tasks are ordered.
 */
void sort_tasks_du(TaskSet *taskset);

/**
 * @brief Sorts the tasks in increased utilization order.
 *
 * @param taskset A pointer to the taskset over which the tasks are ordered.
 */
void sort_tasks_iu(TaskSet *taskset);

/**
 * @brief Assign tasks to processors in system according to the First-Fit heuristic.
 *
 * @param system        A pointer to the total structure.
 * @param total_taskset A pointer to the taskset containing every task.
 *
 * @return true if partitioning succeeded, false otherwise.
 */
bool first_fit(MultiProcessorDS *system, TaskSet* total_taskset);

/**
 * @brief Assign tasks to processors in system according to the Best-Fit heuristic.
 *
 * @param system        A pointer to the total structure.
 * @param total_taskset A pointer to the taskset containing every task.
 *
 * @return true if partitioning succeeded, false otherwise.
 */
bool best_fit(MultiProcessorDS *system, TaskSet* total_taskset);

/**
 * @brief Assign tasks to processors in system according to the Worst-Fit heuristic.
 *
 * @param system        A pointer to the total structure.
 * @param total_taskset A pointer to the taskset containing every task.
 *
 * @return true if partitioning succeeded, false otherwise.
 */
bool worst_fit(MultiProcessorDS *system, TaskSet* total_taskset);

/**
 * @brief Assign tasks to processors in system according to the Next-Fit heuristic.
 *
 * @param system        A pointer to the total structure.
 * @param total_taskset A pointer to the taskset containing every task.
 *
 * @return true if partitioning succeeded, false otherwise.
 */
bool next_fit(MultiProcessorDS *system, TaskSet* total_taskset);

/**
 * @brief Sorts the tasks (DU or IU), then partitions them depending on partitioning heuristic.
 *
 * @param system        A pointer to the total structure.
 * @param total_taskset A pointer to the taskset containing every task.
 *
 * @return true if partitioning succeeded, false otherwise.
 */
bool partition(MultiProcessorDS *system, TaskSet* total_taskset);

#endif // PARITIONER_H