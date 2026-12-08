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
    return n_tasks == 0;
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
        if (processor_utilization(max_load_cpu) + task_utilization(tasks[task_i]) <= 1.0) {
            printf("Assigned task %d to processor %d\n", tasks[task_i]->id, max_load_cpu->id);
            assign_task(max_load_cpu, tasks[task_i]);
            n_tasks--;
        } else break;
    }
    return n_tasks == 0;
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
        if(processor_utilization(min_load_cpu) + task_utilization(tasks[task_i]) <= 1.0) {
            printf("Assigned task %d to processor %d\n", tasks[task_i]->id, min_load_cpu->id);
            assign_task(min_load_cpu, tasks[task_i]);
            n_tasks--;
        } else break;
    }
    return n_tasks == 0;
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
    printf("n_tasks : %d\n", n_tasks);
    return n_tasks==0;
}

bool partition(MultiProcessorDS *system, TaskSet *taskset) {
    if (system->sorting == DU) sort_tasks_du(taskset);
    else sort_tasks_iu(taskset);

    switch (system->heuristic) {
        case FF:
            // First-Fit
            return first_fit(system, taskset);
        case BF:
            // Best-Fit
            return best_fit(system, taskset);
        case WF:
            // Worst-Fit
            return worst_fit(system, taskset);
        case NF:
            // Next-Fit
            return next_fit(system, taskset);
    }
}