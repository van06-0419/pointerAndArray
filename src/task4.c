#include "task4.h"
#include <stdio.h>
#include <stdlib.h>

static void print_array(const char *name, const int *arr)
{
    int i;

    printf("%s: ", name);
    for (i = 0; i < 10; i++)
    {
        printf("%3d", arr[i]);
    }
    printf("\n");
}

void demo_task4(void)
{
    int arrA[10];
    int arrB[10];
    unsigned long addrA, addrB;
    unsigned long diff;
    unsigned long off;
    int i;

    for (i = 0; i < 10; i++)
    {
        arrA[i] = rand() % 100;
        arrB[i] = rand() % 100;
    }

    printf("--- Задача 4: Выход за границы массива + воспроизведение через арифметику указателей ---\n");

    addrA = (unsigned long)arrA;
    addrB = (unsigned long)arrB;
    printf("Базовый адрес arrA = 0x%lX\n", addrA);
    printf("Базовый адрес arrB = 0x%lX\n", addrB);

    if (addrB > addrA)
    {
        diff = addrB - addrA;
        off = diff / sizeof(int);

        printf("arrB расположен после arrA, смещение %lu элементов (%lu байт)\n", off, diff);
        print_array("До изменения arrB", arrB);

        printf("\n[Выход за границы по индексу] arrA[%lu] = 777;   // индекс %lu вне диапазона arrA [0..9]\n", off, off);
        arrA[off] = 777;
        print_array("После изменения arrB", arrB);

        printf("\n[Арифметика указателей] *(arrA + %lu) = 888;   // p[k] эквивалентно *(p+k)\n", off);
        *(arrA + off) = 888;
        print_array("После второго изменения arrB", arrB);

        printf("\n[Фиксированный индекс] arrA[15] = 555;  (эффект зависит от раскладки стека компилятора)\n");
        arrA[15] = 555;
        print_array("После выхода arrA[15] за границы arrB", arrB);
        print_array("После выхода arrA[15] за границы arrA", arrA);
    }
    else
    {
        diff = addrA - addrB;
        off = diff / sizeof(int);

        printf("arrA расположен после arrB, смещение %lu элементов (%lu байт)\n", off, diff);
        print_array("До изменения arrA", arrA);

        printf("\n[Выход за границы по индексу] arrB[%lu] = 777;   // индекс %lu вне диапазона arrB [0..9]\n", off, off);
        arrB[off] = 777;
        print_array("После изменения arrA", arrA);

        printf("\n[Арифметика указателей] *(arrB + %lu) = 888;   // p[k] эквивалентно *(p+k)\n", off);
        *(arrB + off) = 888;
        print_array("После второго изменения arrA", arrA);

        printf("\n[Фиксированный индекс] arrB[15] = 555;  (эффект зависит от раскладки стека компилятора)\n");
        arrB[15] = 555;
        print_array("После выхода arrB[15] за границы arrA", arrA);
        print_array("После выхода arrB[15] за границы arrB", arrB);
    }

    printf("\nВывод: выход за границы массива не даёт синтаксической ошибки, но молча изменяет данные соседнего массива.\n");
    printf("        Арифметика указателей *(p + k) даёт ровно тот же эффект, что и индексация p[k].\n\n");
}
