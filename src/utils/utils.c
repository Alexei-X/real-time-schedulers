#include "utils.h"
#include <stdio.h>
#include <math.h>

int euclid(int a, int b) {
    if (a == 0) return b;
    return euclid(b%a, a);
}

int compute_hyperperiod(TaskSet *taskset) {
    int n = taskset->n_tasks;
    Task **tasks = taskset->tasks;
    int P = tasks[0]->period;
    for (int i = 1; i < n; i++) {
        P = (P*tasks[i]->period/euclid(P, tasks[i]->period));
    }
    return P;
}

bool double_equal(double a, double b) {
    return fabs(a - b) < 1e-7;
}

int diff_plus(int a, int b) {
    int diff = a - b;
    if (diff < 0) return 0;
    return diff;
}

void print_failure(int sch) {
    printf("Task set not schedulable ");
    switch (sch) {
        case RM:
            printf("under Rate Monotonic.");
            break;
        case DM:
            printf("under Deadline Monotonic.");
            break;
        case EDF:
            printf("under Earliest Deadline First.");
            break;
    }
}

void print_success(int sch) {
    printf("TaskSet is schedulable ");
    switch (sch) {
        case RM:
            printf("under Rate Monotonic.");
            break;
        case DM:
            printf("under Deadline Monotonic.");
            break;
        case EDF:
            printf("under Earliest Deadline First.");
            break;
    }
}
void print_result(int result, int sch) {
    if (result == 0) {
        print_success(sch);
    } else if (result == 3 || result == 4) {
        print_failure(sch);
    }
}