#include "task1.h"
#include <stdarg.h>
#include <stdio.h>
#include "common.h"

double average_variadic(int count, ...)
{
    va_list ap;
    double sum = 0.0;
    int i;

    va_start(ap, count);
    for (i = 0; i < count; i++)
    {
        sum += va_arg(ap, double);
    }
    va_end(ap);

    if (count == 0) return 0.0;
    else return sum / count;
}

void demo_task1(void)
{
    double a1 = rand_double();
    double a2 = rand_double();
    double a3 = rand_double();
    double a4 = rand_double();
    double a5 = rand_double();
    double a6 = rand_double();
    double a7 = rand_double();
    double a8 = rand_double();
    double a9 = rand_double();
    double a10 = rand_double();
    double avg;

    printf("task 1\n");
    printf("10 случайных чисел: ");
    printf("%6.2f %6.2f %6.2f %6.2f %6.2f %6.2f %6.2f %6.2f %6.2f %6.2f\n", a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);

    avg = average_variadic(10, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
    printf("Арифметическое среднее = %.3f\n\n", avg);
}
