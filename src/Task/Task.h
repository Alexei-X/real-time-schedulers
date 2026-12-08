#ifndef TASK_H
#define TASK_H

#include "../Job/Job.h"
#include "../enums/enums.h"

#define MAX_TASKS 20

/**
 * @brief Represents a task.
 */
typedef struct Task {
    int id;       ///< Unique id of the task
    int offset;   ///< Offset of the task
    int wcet;     ///< Worst Case Execution Time
    int deadline; ///< Relative Deadline of the task
    int period;   ///< Period of the task
} Task;

/**
 * @brief Represents a set of tasks.
 */
typedef struct TaskSet {
    int n_tasks;  ///< Number of tasks in the set
    Task **tasks; ///< Array of pointers to tasks
} TaskSet;


/**
 * @brief Creates a new taskset based on an input file.
 *
 * @param task_file The path of the file.
 *
 * @return A pointer to the created taskset.
 */
TaskSet *create_taskset(char *task_file);

/**
 * @brief Frees a task.
 *
 * @param task A pointer to the task.
 */
void free_task(Task *task);

/**
 * @brief Frees a taskset.
 *
 * @param taskset A pointer to the taskset.
 */
void free_taskset(TaskSet *taskset);

/**
 * @brief Initialize an empty taskset.
 *
 * @return A pointer to an empty taskset.
 */
TaskSet *init_empty_taskset();

/**
 * @brief Adds a task to a taskset.
 *
 * @param taskset A pointer to the taskset.
 * @param task    A pointer to the task to add.
 *
 * @return true if task succesfully added, false otherwise.
 */
bool add_task(TaskSet *taskset, Task *task);

/**
 * @brief Creates a new task.
 *
 * @param id       The id of the task.
 * @param offset   The offset of the task.
 * @param wcet     The worst case execution time.
 * @param deadline The relative deadline of the task.
 * @param period   The period of the task.
 *
 * @return A pointer to the create task.
 */
Task *create_task(int id, int offset, int wcet, int deadline, int period);



/**
 * @brief Release a job of a task if it's the time.
 *
 * @param task         A pointer to the task.
 * @param arrival_time The current time of simulation.
 *
 * @return A pointer to the released job, or NULL if no job was released.
 */
Job *release_job(Task *task, int arrival_time);

/**
 * @brief Determines the type of a taskset.
 *
 * @param taskset A pointer to the taskset.
 *
 * @return The type of the taskset.
 */
int determine_type_taskset(TaskSet *taskset);

/**
 * @brief Computes the utilization of a task.
 *
 * @param task A pointer to the task.
 *
 * @return The utilization of the task.
 */
double task_utilization(Task *task);

/**
 * @brief Computes the total utilization of a taskset.  
 *
 * @param taskset A pointer to the taskset.
 *
 * @return The total utilization of the taskset.
 */
double total_util(TaskSet *taskset);

/**
 * @brief Prints a task and its parameters.
 *
 * @param task A pointer to the task.
 */
void print_task(Task *task);

/**
 * @brief Prints a taskset by printing every task inside it.
 *
 * @param taskset A pointer to the taskset.
 */
void print_taskset(TaskSet *taskset);

#endif // TASK_H
