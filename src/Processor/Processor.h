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
MultiProcessorDS *create_MPDS(int n_cpus, int heuristic, int sorting);
double processor_utilization(Processor *processor);
void assign_task(Processor *processor, Task *task);

void print_processor(Processor *processor);
void print_system(MultiProcessorDS *system);

#endif // PROCESSOR_H