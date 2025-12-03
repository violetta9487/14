#define _CRT_SECURE_NO_DEPRECATE
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdarg.h>
#include <float.h>

#define N 1000 

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double calculate_y(double x);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
double find_min_after_position(double* ptr_array, int n, ...);

int main() {
    setlocale(LC_ALL, "RUS");
    double array[N];
    int size;
    double* result;
    double sum_result;
    int found_index;
    double search_element;
    int begin, end;
    int position_k;
    double min_value;

    printf("Введите размер массива (не более %d) > ", N);
    scanf("%d", &size);

    if (size <= 0 || size > N) {
        printf("Некорректный размер массива. Допустимый диапазон: 1-%d\n", N);
        return 1;
    }

    printf("\n=== Заполнение массива ===\n");
    result = full_elements(array, size);
    printf("Массив заполнен. Возвращен указатель на: %p\n", result);

    printf("\n=== Печать исходного массива ===\n");
    put_elements(array, size);

    printf("\n=== Вычисление суммы элементов в диапазоне ===\n");
    printf("Введите начальный индекс (от 0 до %d): ", size - 1);
    scanf("%d", &begin);
    printf("Введите конечный индекс (от %d до %d): ", begin, size - 1);
    scanf("%d", &end);

    if (begin >= 0 && begin < size && end >= begin && end < size) {
        sum_result = sum_elements(array, begin, end);
        printf("Сумма элементов массива с индекса %d по %d: %.4f\n",
            begin, end, sum_result);
    }
    else {
        printf("Некорректные индексы!\n");
    }

    printf("\n=== Поиск элемента в массиве ===\n");
    printf("Введите значение для поиска: ");
    scanf("%lf", &search_element);

    found_index = find_element(array, size, search_element);
    if (found_index != -1) {
        printf("Элемент %.4f найден на позиции %d\n", search_element, found_index);
    }
    else {
        printf("Элемент %.4f не найден в массиве\n", search_element);
    }

    printf("\n=== Поиск минимального значения после позиции K ===\n");
    printf("Введите позицию K (от 0 до %d): ", size - 2);
    scanf("%d", &position_k);

    if (position_k >= 0 && position_k < size - 1) {
        min_value = find_min_after_position(array, size, position_k);
        if (min_value != DBL_MAX) {
            printf("Минимальное значение среди элементов после позиции %d: %.4f\n",
                position_k, min_value);
        }
        else {
            printf("Невозможно найти минимальное значение (массив слишком мал)\n");
        }
    }
    else {
        printf("Некорректная позиция K!\n");
    }

    printf("\n=== Альтернативный вызов функции (с дополнительными параметрами) ===\n");
    printf("Минимальное значение после позиции %d: %.4f\n",
        size / 2, find_min_after_position(array, size, size / 2, 0));

    printf("\n=== Обработка массива ===\n");
    result = calc_elements(array, size);
    printf("Массив обработан. Возвращен указатель на: %p\n", result);

    printf("\n=== Печать обработанного массива ===\n");
    put_elements(array, size);

    printf("\n=== Поиск минимального значения в обработанном массиве ===\n");
    min_value = find_min_after_position(array, size, 0, 1); 
    if (min_value != DBL_MAX) {
        printf("Минимальное значение среди элементов после позиции 0: %.4f\n", min_value);
    }

    printf("\n=== Сумма всех элементов обработанного массива ===\n");
    sum_result = sum_elements(array, 0, size - 1);
    printf("Сумма всех элементов массива: %.4f\n", sum_result);

    return 0;
}

double* full_elements(double* ptr_array, int n) {
    double x;

    for (int i = 0; i < n; i++) {
        x = i * 0.5;  
        ptr_array[i] = calculate_y(x); 
    }

    return ptr_array; 
}

int put_elements(double* ptr_array, int n) {
    int count = 0; 

    printf("Элементы массива (всего %d):\n", n);
    for (int i = 0; i < n; i++) {
        printf("array[%d] = %10.4f", i, ptr_array[i]);
        count++;

        if ((i + 1) % 3 == 0 || i == n - 1) {
            printf("\n");
        }
        else {
            printf(" | ");
        }
    }

    return count;
}

double* calc_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        if (ptr_array[i] >= 0) {
            ptr_array[i] = sqrt(ptr_array[i]); 
        }
        else {
            ptr_array[i] = ptr_array[i] * ptr_array[i]; 
        }
    }

    return ptr_array;  
}

double calculate_y(double x) {
    return sin(x) * cos(x) + x / 2.0 - 0.5;
}

double sum_elements(double* ptr_array, int begin, int end) {
    double sum = 0.0;

    if (begin < 0 || end < begin) {
        printf("Ошибка: некорректные индексы в sum_elements()\n");
        return 0.0;
    }

    for (int i = begin; i <= end; i++) {
        sum += ptr_array[i];
    }

    return sum;
}

int find_element(double* ptr_array, int n, double element) {
    const double epsilon = 1e-9;

    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < epsilon) {
            return i;  
        }
    }
    return -1; 
}

double find_min_after_position(double* ptr_array, int n, ...) {
    va_list args;  
    int position_k;

    va_start(args, n);
    position_k = va_arg(args, int);

    va_end(args);
    if (position_k < 0 || position_k >= n - 1) {
        printf("Ошибка: некорректная позиция K=%d (размер массива=%d)\n", position_k, n);
        return DBL_MAX; 
    }

    double min_value = ptr_array[position_k + 1];

    for (int i = position_k + 2; i < n; i++) {
        if (ptr_array[i] < min_value) {
            min_value = ptr_array[i];
        }
    }
    return min_value;
}

