#ifndef UTILS_H
#define UTILS_H

#include "../enums/enums.h"
#include "../Task/Task.h"

/**
 * @brief Euclid algorithm to find GCD of 2 numbers.
 *
 * @param a The first number.
 * @param b The second number.
 *
 * @return GCD(a, b).
 */
int euclid(int a, int b);

/**
 * @brief Computes the hyperperiod of a taskset by computing the lcm of every period.
 *
 * @param taskset A pointer to the taskset.
 *
 * @return The hyperperiod of every tasks.
 */
int compute_hyperperiod(TaskSet *taskset);

/**
 * @brief Checks if 2 double numbers are equal, with a margin of 1e-7.
 *
 * @param a The first number.
 * @param b The second number.
 *
 * @return true if both numbers are equal, false otherwise.
 */
bool double_equal(double a, double b);

/**
 * @brief Implementation of max(a-b, 0). Used for computation of Sn in theorem 45 of Curriculum Guide.
 *
 * @param a The first number.
 * @param b The second number.
 *
 * @return max(a-b, 0).
 */
int diff_plus(int a, int b);

void print_failure(int sch);
void print_success(int sch);
void print_result(int result, int sch);

#endif // UTILS_H