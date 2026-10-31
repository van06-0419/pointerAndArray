#include "task3.h"
#include <stdio.h>
#include <math.h>
#include "common.h"

double calc_expression(double x, double y, double z)
{
    double l;
    l = 0.5 * x * x + 3.0 * log(x + y) + sqrt(fabs(0.1 * y * z)) - sqrt(fabs(x * z));

    return l;
}

double compute_expression(double x, double y, double z, double (*func)(double, double, double))
{
    return func(x, y, z);
}

void demo_task3(void)
{
    double x = rand_double_positive();
    double y = rand_double_positive();
    double z = rand_double_positive();
    double result;

    printf("task 3\n");
    printf("x = %.3f, y = %.3f, z = %.3f\n", x, y, z);

    result = compute_expression(x, y, z, calc_expression);
    printf("Результат l = %.6f\n\n", result);
}
