#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

double* full_elements_rand(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int delete_k(double* ptr_arr, int size, int k);
double* insert(double* ptr_arr, int* size, int index, double num);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    srand((unsigned)time(NULL));

    int size = 0;
    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0)
    {
        puts("error: некорректный размер массива");
        return -1;
    }

    double* ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL)
    {
        puts("error");
        return -1;
    }

    full_elements_rand(ptr_array, size);
    printf("\nИсходный массив (случайные числа от -1 до 1):\n");
    put_elements(ptr_array, size);

    /* Задание 2.1 (вариант 8): удаление всех элементов меньше среднего арифметического */
    double sum = 0.0;
    for (int i = 0; i < size; i++)
        sum += ptr_array[i];
    double avg = sum / size;
    printf("\nСреднее арифметическое: %.4f\n", avg);

    for (int i = 0; i < size; )
    {
        if (ptr_array[i] < avg)
            size = delete_k(ptr_array, size, i);
        else
            i++;
    }

    printf("\nМассив после удаления элементов < среднего (2.1):\n");
    put_elements(ptr_array, size);

    /* Задание 2.2 (вариант 8): вставка -999 перед первым отрицательным */
    int first_neg = -1;
    for (int i = 0; i < size; i++)
    {
        if (ptr_array[i] < 0)
        {
            first_neg = i;
            break;
        }
    }

    if (first_neg != -1)
    {
        ptr_array = insert(ptr_array, &size, first_neg, -999.0);
        printf("\nМассив после вставки -999 перед первым отрицательным (2.2):\n");
    }
    else
    {
        printf("\nОтрицательных элементов не найдено, вставка не выполнена (2.2):\n");
    }
    put_elements(ptr_array, size);

    free(ptr_array);
    return 0;
}

/* Заполнение массива случайными вещественными числами от -1 до 1 */
double* full_elements_rand(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        ptr_array[i] = -1.0 + 2.0 * ((double)rand() / RAND_MAX);
    }
    return ptr_array;
}

/* Вывод элементов массива */
int put_elements(double* ptr_array, int size)
{
    if (size <= 0)
    {
        printf("(массив пуст)\n");
        return 0;
    }
    for (int i = 0; i < size; i++)
    {
        printf("a[%d] = %.3f\n", i, ptr_array[i]);
    }
    return size;
}

/* Удаление элемента по индексу k */
int delete_k(double* ptr_arr, int size, int k)
{
    int n = size - 1;
    for (int i = k; i < (size - 1); i++)
        ptr_arr[i] = ptr_arr[i + 1];
    return n;
}

/* Вставка значения num по индексу index с перевыделением памяти */
double* insert(double* ptr_arr, int* size, int index, double num)
{
    int size_n = (*size) + 1;
    if (ptr_arr == NULL) return NULL;
    double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL) return ptr_arr;
    ptr_arr = ptr_arr_n;
    for (int i = size_n - 1; i > index; i--)
        ptr_arr[i] = ptr_arr[i - 1];
    ptr_arr[index] = num;
    *size = size_n;
    return ptr_arr;
}
