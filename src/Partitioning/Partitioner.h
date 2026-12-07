#ifndef PARTITIONER_H
#define PARTITIONER_H

#include "../Scheduling/Schedulers.h"
#include "../Processor/Processor.h"
#include "../utils/utils.h"

void sort_tasks_du(TaskSet *taskset);
void sort_tasks_iu(TaskSet *taskset);
bool first_fit(MultiProcessorDS *system, TaskSet* total_taskset);
bool best_fit(MultiProcessorDS *system, TaskSet* total_taskset);
bool worst_fit(MultiProcessorDS *system, TaskSet* total_taskset);
bool next_fit(MultiProcessorDS *system, TaskSet* total_taskset);
void partition(MultiProcessorDS *system, TaskSet* total_taskset);

#endif // PARITIONER_H