#include "common.h"
#include <stdlib.h>

double rand_double(void)
{
    return (double)rand() / (double)RAND_MAX * 100.0;
}

double rand_double_positive(void)
{
    return (double)rand() / (double)RAND_MAX * 99.0 + 1.0;
}
