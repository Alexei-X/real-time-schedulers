#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "../Task/Task.h"

/**
 * @brief Represents one processor.
 */
typedef struct Processor {
    int id;             ///< Unique id number of the processor
    TaskSet *taskset;   ///< TaskSet containing every task assigned to the processor
} Processor;

/**
 * @brief Represents a complete system with multiple processors. 
 */
typedef struct MultiProcessorDS {
    int n_cpus;             ///< Number of processors
    Processor **processors; ///< Pointer to an array of processors
    int heuristic;          ///< Heuristic for partitioning (0 = FF, 1 = BF, 2 = NF, 3 = WF)
    int sorting;            ///< Sorting of tasks (0 = DU, 1 = IU)
} MultiProcessorDS;

/**
 * @brief Creates a processor with no tasks assigned to it.
 *
 * @param id The id number for the processor.
 *
 * @return A pointer to the created processor.
 */
Processor *create_processor_empty(int id);

/**
 * @brief Frees a processor.
 * 
 * @param processor A pointer to the processor.
 */
void free_processor(Processor *processor);

/**
 * @brief Creates a new system of multiple processors.
 *
 * @param n_cpus    The total number of processors.
 * @param heuristic The heuristic used for partioning.
 * @param sorting   The sorting of the tasks.
 *
 * @return A pointer to the created system.
 */
MultiProcessorDS *create_MPDS(int n_cpus, int heuristic, int sorting);

/**
 * @brief Frees a system of multiple processors.
 *
 * @param system A pointer to the system.
 */
void free_mpds(MultiProcessorDS *system);

/**
 * @brief Computes the utilization of a processor.
 *
 * @param processor A pointer to the processor.
 *
 * @return Processor's utilization.
 */
double processor_utilization(Processor *processor);

/**
 * @brief Assigns a new task to the taskset of a processore.
 *
 * @param processor A pointer to the processor.
 * @param task      A pointer to the task to add.
 *
 * @return true if the task has been assigned, false if it failed.
 */
bool assign_task(Processor *processor, Task *task);

/**
 * @brief Prints a processor and its parameters.
 *
 * @param processor A pointer to the processor.
 */
void print_processor(Processor *processor);

/**
 * @brief Prints a system and its parameters.
 *
 * @param system A pointer to the system.
 */
void print_system(MultiProcessorDS *system);

#endif // PROCESSOR_H