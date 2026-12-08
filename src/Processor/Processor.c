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
    new_processor->taskset = init_empty_taskset();

    return new_processor;
}

static void free_processor_taskset(TaskSet *taskset) {
    if (!taskset) return;
    free(taskset->tasks);
    free(taskset);
}

void free_processor(Processor *processor) {
    if (!processor) return;
    free_processor_taskset(processor->taskset);
    free(processor);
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
    system->processors = (Processor**) calloc(n_cpus, sizeof(*system->processors));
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

void free_mpds(MultiProcessorDS *system) {
    if (!system) return;
    for (int i = 0; i < system->n_cpus; i++)
        free_processor(system->processors[i]);
    free(system->processors);
    free(system);
}

double processor_utilization(Processor *processor) {
    TaskSet *taskset = processor->taskset;
    int n_tasks = taskset->n_tasks;
    Task **tasks = taskset->tasks;
    double total_util = 0.0;
    for (int i = 0; i < n_tasks; i++) {
        double util = (double) tasks[i]->wcet / (double) tasks[i]->period;
        total_util += util;
    }
    return total_util;
}

bool assign_task(Processor *processor, Task *task) {
    return add_task(processor->taskset, task);
}

void print_processor(Processor *processor) {
    printf("------------------------\n");
    printf("Processor n°%d : \n", processor->id);
    printf("Taskset : \n");
    print_taskset(processor->taskset);
    printf("------------------------\n");
}

void print_system(MultiProcessorDS *system) {
    printf("Displaying whole system.\n");
    for (int i = 0; i < system->n_cpus; i++) {
        print_processor(system->processors[i]);
    }
}