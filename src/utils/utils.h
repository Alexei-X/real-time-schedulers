#ifndef UTILS_H
#define UTILS_H

#include "../Schedulers/Schedulers.h"

int euclid(int a, int b);
int compute_hyperperiod(TaskSet *taskset);

void print_failure(enum Scheduling sch);
void print_success(enum Scheduling sch);
void print_result(int result, enum Scheduling sch);

#endif // UTILS_H