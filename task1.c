#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);

int main(void)
{
    setlocale(LC_ALL, "Rus");

    double* ptr_array = NULL;
    double* res_array = NULL;
    int size = 0;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0)
    {
        puts("error: некорректный размер массива");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL)
    {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);
    res_array = calc_elements(ptr_array, size);
    if (res_array == NULL)
    {
        free(ptr_array);
        puts("error");
        return -1;
    }

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    printf("\nПреобразованный массив:\n");
    put_elements(res_array, size);

    free(ptr_array);
    free(res_array);

    return 0;
}

/* Заполнение массива значениями собственной функции: y = x^2 - 2*sin(x) */
double* full_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        double x = (double)i * 0.5;
        ptr_array[i] = x * x - 2.0 * sin(x);
    }
    return ptr_array;
}

/* Обработка элементов массива (новый динамический массив с результатом) */
/* Примечание: при необходимости замените формулу на свой вариант лаб. 11, зад. 1.3 */
double* calc_elements(double* ptr_array, int size)
{
    double* new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL)
        return NULL;

    for (int i = 0; i < size; i++)
    {
        if (ptr_array[i] < 0)
            new_array[i] = 0.0;
        else
            new_array[i] = ptr_array[i] * 2.0;
    }
    return new_array;
}

/* Вывод элементов массива */
int put_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("a[%d] = %.3f\n", i, ptr_array[i]);
    }
    return size;
}
