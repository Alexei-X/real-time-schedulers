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