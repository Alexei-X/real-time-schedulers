#include "Partitioner.h"
#include <stdio.h>

// Inspired from insertion sort presented in https://www.geeksforgeeks.org/dsa/insertion-sort-algorithm/
void sort_tasks_du(TaskSet *taskset) {
    for (int i = 1; i < taskset->n_tasks; i++) {
        Task* key = taskset->tasks[i];
        int j = i - 1;
        while (j >= 0 && task_utilization(taskset->tasks[j]) < task_utilization(key)) {
            taskset->tasks[j+1] = taskset->tasks[j];
            j--;
        }
        taskset->tasks[j+1] = key;
    }
}

void sort_tasks_iu(TaskSet *taskset) {
    for (int i = 1; i < taskset->n_tasks; i++) {
        Task* key = taskset->tasks[i];
        int j = i - 1;
        while (j >= 0 && task_utilization(taskset->tasks[j]) > task_utilization(key)) {
            taskset->tasks[j+1] = taskset->tasks[j];
            j--;
        }
        taskset->tasks[j+1] = key;
    }
}

bool first_fit(MultiProcessorDS *system, TaskSet *taskset) {
    int n_tasks = taskset->n_tasks;
    Processor **processors = system->processors;
    Task **tasks = taskset->tasks;
    int n_cpus = system->n_cpus;
    for (int task_i = 0; task_i < taskset->n_tasks; task_i++) {
        for (int cpu_i = 0; cpu_i < n_cpus; cpu_i++) {
            double free_place = 1.0 - processor_utilization(processors[cpu_i]);
            double task_util = task_utilization(tasks[task_i]);
            if (free_place > task_util || double_equal(free_place, task_util)) {
                printf("Assigned task %d to processor %d\n", tasks[task_i]->id, cpu_i);
                assign_task(processors[cpu_i], tasks[task_i]);
                n_tasks--;
                break;
            }
        }
    }
    return !(n_tasks%2);
}

bool best_fit(MultiProcessorDS *system, TaskSet *taskset) {
    int n_tasks = taskset->n_tasks;
    Processor **processors = system->processors;
    Task **tasks = taskset->tasks;
    int n_cpus = system->n_cpus;
    for (int task_i = 0; task_i < taskset->n_tasks; task_i++) {
        Processor *max_load_cpu = processors[0];
        for (int cpu_i = 1; cpu_i < n_cpus; cpu_i++) {
            if (processor_utilization(processors[cpu_i]) > processor_utilization(max_load_cpu)) {
                max_load_cpu = processors[cpu_i];
            }
        }
        printf("Assigned task %d to processor %d\n", tasks[task_i]->id, max_load_cpu->id);
        assign_task(max_load_cpu, tasks[task_i]);
        n_tasks--;
    }
    return !(n_tasks%2);
}

bool worst_fit(MultiProcessorDS *system, TaskSet *taskset) {
    int n_tasks = taskset->n_tasks;
    Processor **processors = system->processors;
    Task **tasks = taskset->tasks;
    int n_cpus = system->n_cpus;
    for (int task_i = 0; task_i < taskset->n_tasks; task_i++) {
        Processor *min_load_cpu = processors[0];
        int min_index = 0;
        for (int cpu_i = 1; cpu_i < n_cpus; cpu_i++) {
            if (processor_utilization(processors[cpu_i]) < processor_utilization(min_load_cpu)) {
                min_load_cpu = processors[cpu_i];
                min_index = cpu_i;
            }
        }
        if(!assign_task(min_load_cpu, tasks[task_i])) {
            printf("Couldn't assign task %d to processor %d\n", task_i, min_index);
            break;
        }
        printf("Assigned task %d to processor %d\n", tasks[task_i]->id, min_load_cpu->id);
        n_tasks--;
    }
    return !(n_tasks%2);
}

bool next_fit(MultiProcessorDS *system, TaskSet *taskset) {
    int n_tasks = taskset->n_tasks;
    Processor **processors = system->processors;
    Task **tasks = taskset->tasks;
    int n_cpus = system->n_cpus;
    int current_cpu = 0;
    for (int task_i = 0; task_i < taskset->n_tasks; task_i++) {
        double free_place = 1.0 - processor_utilization(processors[current_cpu]);
        double task_util = task_utilization(tasks[task_i]);
        if (free_place < task_util) {
            current_cpu++;
            if (current_cpu >= n_cpus) break;
        }
        assign_task(processors[current_cpu], tasks[task_i]);
        n_tasks--;
    }
    return !(n_tasks%2);
}

void partition(MultiProcessorDS *system, TaskSet *taskset) {
    if (system->sorting == DU) sort_tasks_du(taskset);
    else sort_tasks_iu(taskset);

    switch (system->heuristic) {
        case FF:
            // First-Fit
            first_fit(system, taskset);
            break;
        case BF:
            // Best-Fit
            best_fit(system, taskset);
            break;
        case WF:
            // Worst-Fit
            worst_fit(system, taskset);
            break;
        case NF:
            // Next-Fit
            next_fit(system, taskset);
            break;
    }
}