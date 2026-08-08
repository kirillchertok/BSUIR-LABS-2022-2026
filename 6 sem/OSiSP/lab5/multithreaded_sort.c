#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Структура для передачи данных в поток
typedef struct {
    int* array;
    int left;
    int right;
} ThreadData;

// Функция для обмена элементов массива
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Функция для разделения массива (часть QuickSort)
int partition(int* array, int left, int right) {
    int pivot = array[right];
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (array[j] < pivot) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[right]);
    return i + 1;
}

// Функция QuickSort
void quickSort(int* array, int left, int right) {
    if (left < right) {
        int pi = partition(array, left, right);
        quickSort(array, left, pi - 1);
        quickSort(array, pi + 1, right);
    }
}

// Функция, которую выполняет каждый поток
void* threadSort(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    quickSort(data->array, data->left, data->right);
    pthread_exit(NULL);
}

// Функция для слияния двух отсортированных частей массива
void merge(int* array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (int i = 0; i < n2; i++)
        R[i] = array[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Использование: %s <размер массива> <количество потоков>\n", argv[0]);
        return 1;
    }

    int arraySize = atoi(argv[1]);
    int numThreads = atoi(argv[2]);

    if (numThreads <= 0 || arraySize <= 0) {
        printf("Размер массива и количество потоков должны быть положительными числами.\n");
        return 1;
    }

    // Выделение памяти для массива
    int* array = (int*)malloc(arraySize * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < arraySize; i++) {
        array[i] = rand() % 1000;  // Заполнение массива случайными числами
    }

    // Вывод исходного массива
    printf("Исходный массив:\n");
    for (int i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Разделение массива на части для каждого потока
    pthread_t threads[numThreads];
    ThreadData threadData[numThreads];
    int partSize = arraySize / numThreads;

    clock_t start = clock();

    for (int i = 0; i < numThreads; i++) {
        threadData[i].array = array;
        threadData[i].left = i * partSize;
        threadData[i].right = (i == numThreads - 1) ? arraySize - 1 : (i + 1) * partSize - 1;

        pthread_create(&threads[i], NULL, threadSort, &threadData[i]);
    }

    // Ожидание завершения всех потоков
    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Слияние отсортированных частей
    for (int i = 1; i < numThreads; i++) {
        merge(array, 0, threadData[i - 1].right, threadData[i].right);
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    // Вывод отсортированного массива
    printf("Отсортированный массив:\n");
    for (int i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Вывод времени выполнения
    printf("Время выполнения: %.6f секунд\n", time_spent);

    // Освобождение памяти
    free(array);

    return 0;
}