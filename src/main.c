#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"

int main(void)
{
    srand((unsigned int)time(NULL));

    demo_task1();   /* 任务1：可变参数函数求平均值 */
    demo_task2();   /* 任务2：指针作为参数求平均值 */
    demo_task3();   /* 任务3：函数作为参数（函数指针） */
    demo_task4();   /* 任务4：数组越界 + 指针运算 */

    return 0;
}
