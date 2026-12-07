#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "../Task/Task.h"

typedef struct Processor {
    int id;
    TaskSet *taskset;
} Processor;

typedef struct MultiProcessorDS {
    int n_cpus;
    Processor **processors;
    int heuristic;
    int sorting; 
} MultiProcessorDS;

Processor *create_processor_empty(int id);
Processor *create_processor(int id, TaskSet *taskset);
MultiProcessorDS *create_MPDS(int n_cpus, int heuristic, int sorting);
float processor_utilization(Processor *processor);

#endif // PROCESSOR_H