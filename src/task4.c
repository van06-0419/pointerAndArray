#include "task4.h"
#include <stdio.h>
#include <stdlib.h>

static void print_array(const char *name, const int *arr)
{
    int i;

    printf("%s：", name);
    for (i = 0; i < 10; i++)
    {
        printf("%3d", arr[i]);
    }
    printf("\n");
}

void demo_task4(void)
{
    int arrA[10];                    /* 数组A / массив A */
    int arrB[10];                    /* 数组B / массив B */
    unsigned long addrA, addrB;      /* 两数组首地址 / адреса массивов */
    unsigned long diff;              /* 地址差（字节）/ разница адресов (байты) */
    unsigned long off;               /* 元素偏移 / смещение в элементах */
    int i;

    /* 初始化两个各含10个随机数的数组 */
    for (i = 0; i < 10; i++)
    {
        arrA[i] = rand() % 100;
        arrB[i] = rand() % 100;
    }

    printf("--- 任务4：数组越界修改 + 指针运算复现 ---\n");

    /* 取地址：数组名即首元素地址 */
    addrA = (unsigned long)arrA;
    addrB = (unsigned long)arrB;
    printf("arrA 首地址 = 0x%lX\n", addrA);
    printf("arrB 首地址 = 0x%lX\n", addrB);

    if (addrB > addrA)
    {
        diff = addrB - addrA;
        off = diff / sizeof(int);   /* arrB 相对 arrA 的元素偏移 */

        printf("arrB 位于 arrA 之后，偏移 %lu 个元素（%lu 字节）\n", off, diff);
        print_array("修改前 arrB", arrB);

        /* ---- 方式一：下标越界修改相邻数组的元素 ---- */
        printf("\n[下标越界] arrA[%lu] = 777;   // 下标 %lu 已超出 arrA 的范围[0..9]\n", off, off);
        arrA[off] = 777;              /* 实际改写了 arrB[0] */
        print_array("修改后 arrB", arrB);

        /* ---- 方式二：指针运算复现同一现象 ---- */
        printf("\n[指针运算] *(arrA + %lu) = 888;   // p[k] 与 *(p+k) 等价\n", off);
        *(arrA + off) = 888;          /* 等价于 arrA[off] = 888，再次改写 arrB[0] */
        print_array("再次修改后 arrB", arrB);

        /* ---- 附加演示：固定越界下标 arrA[15] ---- */
        printf("\n[固定下标] arrA[15] = 555;  （效果取决于编译器栈布局）\n");
        arrA[15] = 555;
        print_array("arrA[15]越界后 arrB", arrB);
        print_array("arrA[15]越界后 arrA", arrA);
    }
    else
    {
        diff = addrA - addrB;
        off = diff / sizeof(int);   /* arrA 相对 arrB 的元素偏移 */

        printf("arrA 位于 arrB 之后，偏移 %lu 个元素（%lu 字节）\n", off, diff);
        print_array("修改前 arrA", arrA);

        /* ---- 方式一：下标越界修改相邻数组的元素 ---- */
        printf("\n[下标越界] arrB[%lu] = 777;   // 下标 %lu 已超出 arrB 的范围[0..9]\n", off, off);
        arrB[off] = 777;              /* 实际改写了 arrA[0] */
        print_array("修改后 arrA", arrA);

        /* ---- 方式二：指针运算复现同一现象 ---- */
        printf("\n[指针运算] *(arrB + %lu) = 888;   // p[k] 与 *(p+k) 等价\n", off);
        *(arrB + off) = 888;
        print_array("再次修改后 arrA", arrA);

        /* ---- 附加演示：固定越界下标 arrB[15] ---- */
        printf("\n[固定下标] arrB[15] = 555;  （效果取决于编译器栈布局）\n");
        arrB[15] = 555;
        print_array("arrB[15]越界后 arrA", arrA);
        print_array("arrB[15]越界后 arrB", arrB);
    }

    printf("\n结论：越界访问没有语法错误提示，却悄悄修改了相邻数组的数据。\n");
    printf("      指针运算 *(p + k) 与下标 p[k] 效果完全相同。\n\n");
}
