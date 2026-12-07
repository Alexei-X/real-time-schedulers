#include "Processor.h"

#include <stdlib.h>
#include <stdio.h>

Processor *create_processor_empty(int id) {
    Processor *new_processor = (Processor*) malloc(sizeof(Processor));
    if (new_processor == NULL) {
        fprintf(stderr, "Error allocating memory for new processor %d", id);
        exit(5);
    }
    new_processor->id = id;
    new_processor->taskset = NULL;

    return new_processor;
}

Processor *create_processor(int id, TaskSet* taskset) {
    Processor *new_processor = create_processor_empty(id);
    new_processor->taskset = taskset;
    return new_processor;
}

MultiProcessorDS *create_MPDS(int n_cpus, int heuristic, int sorting) {
    MultiProcessorDS *system = (MultiProcessorDS*) malloc(sizeof(MultiProcessorDS));
    if (system == NULL) {
        fprintf(stderr, "Error allocating memory for MultiProcessorDS");
        exit(5);
    }
    system->n_cpus = n_cpus;
    system->heuristic = heuristic;
    system->sorting = sorting;
    system->processors = (Processor**) calloc(n_cpus, sizeof(Processor));
    if (system->processors == NULL) {
        fprintf(stderr, "Error allocating memory for processors when creating MultiProcessorDS");
        exit(5);
    }
    for (int i = 0; i < n_cpus; i++) {
        Processor *processor = create_processor_empty(i);
        system->processors[i] = processor;
    }
    return system;
}

float processor_utilization(Processor *processor) {
    TaskSet *taskset = processor->taskset;
    int n_tasks = taskset->n_tasks;
    Task **tasks = taskset->tasks;
    float total_util = 0.0f;
    for (int i = 0; i < n_tasks; i++) {
        float util = (float) tasks[i]->wcet / (float) tasks[i]->period;
        total_util += util;
    }
    return total_util;
}