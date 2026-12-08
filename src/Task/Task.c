#include "Task.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

TaskSet *create_taskset(char *task_file) {
    FILE *tf = fopen(task_file, "r");
    if (tf == NULL) {
        fprintf(stderr, "Error opening task file.");
        exit(5);
    }
    TaskSet *taskset = (TaskSet*) malloc(sizeof(TaskSet));
    if (taskset == NULL) {
        fprintf(stderr, "Error allocating memory for task set.");
        exit(5);
    }
    taskset->n_tasks = 0;
    taskset->tasks = (Task**) calloc(MAX_TASKS, sizeof(*taskset->tasks));
    char line[100];
    int id = 0;
    while (fgets(line, sizeof(line), tf)) {
        char offset[10] = "          ";
        char wcet[10] = "          ";
        char deadline[10] = "          ";
        char period[10] = "          ";
        char *vals[4] = {offset, wcet, deadline, period};
        int k = 0;
        for (int j = 0; j < 4; j++) {
            char buffer[10] = "          ";
            int i = 0;
            while (1) {
                char ch = line[k];
                if (ch == ';' || ch == '\n') {
                    buffer[i+1] = '\0';
                    strcpy(vals[j], buffer);
                    k++;
                    i = 0;
                    break;
                }
                buffer[i] = ch;
                i++;
                k++;
            }
        }
        Task *new_task = create_task(id, atoi(offset), atoi(wcet), atoi(deadline), atoi(period));
        taskset->tasks[id] = new_task;
        taskset->n_tasks++;
        id++;
    }
    fclose(tf);
    
    return taskset;
}

TaskSet *init_empty_taskset() {
    TaskSet *taskset = (TaskSet*) malloc(sizeof(TaskSet));
    if (taskset == NULL) {
        fprintf(stderr, "Error allocating memory for task set.");
        exit(5);
    }
    taskset->n_tasks = 0;
    taskset->tasks = (Task**) calloc(MAX_TASKS, sizeof(*taskset->tasks));
    return taskset;
}

bool add_task(TaskSet *taskset, Task *task) {
    if (taskset->n_tasks >= MAX_TASKS) return false;
    taskset->tasks[taskset->n_tasks++] = task;
    return true;
}

Task *create_task(int id, int offset, int wcet, int deadline, int period) {
    Task *task = (Task*) malloc(sizeof(Task));
    if (task == NULL) {
        fprintf(stderr, "Error allocating memory for new task");
        exit(5);
    }
    task->id = id;
    task->offset = offset;
    task->wcet = wcet;
    task->deadline = deadline;
    task->period = period;

    return task;
}

void free_task(Task *task) {
    free(task);
}

void free_taskset(TaskSet *taskset) {
    if (!taskset) return;
    for (int i = 0; i < taskset->n_tasks; i++)
        free_task(taskset->tasks[i]);
    free(taskset->tasks);
    free(taskset);
}

Job *release_job(Task *task, int arrival_time) {
    int val = arrival_time - task->offset;
    if (val >= 0 && val % task->period == 0) {
        Job *new_job_p = malloc(sizeof(Job));
        if (new_job_p == NULL) {
            fprintf(stderr, "Error allocating memory for new job");
            exit(5);
        }
        new_job_p->task_id = task->id;
        new_job_p->duration = task->wcet;
        new_job_p->release_time = arrival_time;
        new_job_p->abs_deadline = arrival_time + task->deadline;
        new_job_p->exec_time = 0;
        new_job_p->period = task->period;

        return new_job_p;
    }
    return NULL;
}

int determine_type_taskset(TaskSet *taskset) {
    int n = taskset->n_tasks;
    bool asynchronous = false;
    bool synchronous = true;
    bool arbitrary = false;
    bool constrained = false;
    bool implicit = true;
    for (int i = 0; i < n; i++) {
        if (taskset->tasks[i]->offset != 0) {
            asynchronous = true;
            synchronous = false;
        }
        if (taskset->tasks[i]->deadline < taskset->tasks[i]->period) {
            constrained = true;
            implicit = false;
        }
        if (taskset->tasks[i]->deadline > taskset->tasks[i]->period) {
            arbitrary = true;
            constrained = false;
            implicit = false;
            break;
        }
    }
    if (asynchronous) {
        if (arbitrary) return AS_ARB;
        if (constrained) return AS_CON;
        if (implicit) return AS_IMP;
    } else if (synchronous) {
        if (arbitrary) return SY_ARB;
        if (constrained) return SY_CON;
        if (implicit) return SY_IMP;
    }
}

double task_utilization(Task *task) {
    return (double) task->wcet / (double) task->period;
}

double total_util(TaskSet *taskset) {
    double U = 0.0;
    for (int i = 0; i < taskset->n_tasks; i++) {
        U += task_utilization(taskset->tasks[i]);
    }
    return U;
}

void print_task(Task *task) {
    printf("Task n°%d\n", task->id);
    printf("  Offset : %d | ", task->offset);
    printf("  WCET : %d | ", task->wcet);
    printf("  Deadline : %d | ", task->deadline);
    printf("  Period : %d\n", task->period);
}

void print_taskset(TaskSet *taskset) {
    int typeset = determine_type_taskset(taskset);
    printf("Type of taskset : %d\n", typeset);

    for (int i = 0; i < taskset->n_tasks; i++) {
        print_task(taskset->tasks[i]);
    }
}