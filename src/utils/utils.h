#ifndef UTILS_H
#define UTILS_H

#include "../Scheduling/Schedulers.h"

int euclid(int a, int b);
int compute_hyperperiod(TaskSet *taskset);
bool double_equal(double a, double b);

void print_failure(enum Scheduling sch);
void print_success(enum Scheduling sch);
void print_result(int result, enum Scheduling sch);

#endif // UTILS_H