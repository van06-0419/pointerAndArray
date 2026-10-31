#include "task2.h"
#include <stdio.h>
#include "common.h"

double average_by_array_pointer(const double (*parr)[10])
{
    double sum = 0.0;
    int i;

    for (i = 0; i < 10; i++)
    {
        sum += (*parr)[i];
    }
    return sum / 10.0;
}

void demo_task2(void)
{
    double arr[10];
    double avg;
    int i;

    printf("task 2\n");
    for (i = 0; i < 10; i++)
    {
        arr[i] = rand_double();
    }

    printf("10 случайных чисел: ");
    for (i = 0; i < 10; i++)
    {
        printf("%6.2f", arr[i]);
    }

    avg = average_by_array_pointer(&arr);
    printf("Арифметическое среднее = %.3f\n\n", avg);
}
