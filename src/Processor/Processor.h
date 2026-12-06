#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "../Task/Task.h"

typedef struct Processor {
    int id;
    TaskSet *taskset;
} Processor;

Processor *create_processor_empty(int id);
Processor *create_processor(int id, TaskSet *taskset);
float processor_utilization(Processor *processor);

#endif // PROCESSOR_H