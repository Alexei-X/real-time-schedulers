#ifndef PARTITIONER_H
#define PARTITIONER_H

#include "../Scheduling/Schedulers.h"
#include "../Processor/Processor.h"

void partition(MultiProcessorDS *system, TaskSet* total_taskset, int heuristic);

#endif // PARITIONER_H