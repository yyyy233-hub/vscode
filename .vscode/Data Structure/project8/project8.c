#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int global_n;

void bubbleSort(int arr[], int n);
void selectionSort(int arr[], int n);
void insertionSort(int arr[], int n);
void shellSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
void mergeSort(int arr[], int left, int right);
void merge(int arr[], int left, int mid, int right);
void heapSort(int arr[], int n);
void heapify(int arr[], int n, int i);

void printArray(int arr[], int n);
void copyArray(int source[], int dest[], int n);

int main() {
    printf("学号: 3123040133\n");

    int choice, n;
    int *original = NULL, *arr = NULL;

    printf("请输入待排序数组的元素个数: ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("数组大小必须为正数。\n");
        return 1;
    }
    global_n = n;

    original = (int*)malloc(n * sizeof(int));
    arr = (int*)malloc(n * sizeof(int));
    if (!original || !arr) {
        printf("内存分配失败。\n");
        return 1;
    }

    printf("请选择数据输入方式:\n");
    printf("1. 手动输入\n");
    printf("2. 随机生成 (0-99)\n");
    int inputChoice;
    scanf("%d", &inputChoice);
    if (inputChoice == 1) {
        printf("请输入%d个整数，用空格或回车分隔:\n", n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &original[i]);
        }
    } else {
        srand(time(NULL));
        printf("随机生成数组: ");
        for (int i = 0; i < n; i++) {
            original[i] = rand() % 100;
        }
        printArray(original, n);
    }

    printf("\n请选择排序算法:\n");
    printf("1. 冒泡排序\n");
    printf("2. 选择排序\n");
    printf("3. 插入排序\n");
    printf("4. 希尔排序\n");
    printf("5. 快速排序\n");
    printf("6. 归并排序\n");
    printf("7. 堆排序\n");
    printf("8. 退出程序\n");

    while (1) {
        printf("请输入序号 (1-8): ");
        scanf("%d", &choice);

        if (choice == 8) {
            printf("程序退出。\n");
            break;
        }

        if (choice >= 1 && choice <= 7) {
            copyArray(original, arr, n);
            printf("\n原始数组: ");
            printArray(arr, n);
            printf("\n排序过程:\n");

            switch(choice) {
                case 1: bubbleSort(arr, n); break;
                case 2: selectionSort(arr, n); break;
                case 3: insertionSort(arr, n); break;
                case 4: shellSort(arr, n); break;
                case 5: quickSort(arr, 0, n-1); break;
                case 6: mergeSort(arr, 0, n-1); break;
                case 7: heapSort(arr, n); break;
            }

            printf("\n排序后数组: ");
            printArray(arr, n);
            printf("\n");
        } else {
            printf("无效选择，请重新输入。\n");
        }
    }

    free(original);
    free(arr);
    return 0;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}

void bubbleSort(int arr[], int n) {
    int temp;
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        printf("第%d趟: ", i + 1);
        printArray(arr, n);
        if (!swapped) break;
    }
}

void selectionSort(int arr[], int n) {
    int minIdx, temp;
    for (int i = 0; i < n - 1; i++) {
        minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
        printf("第%d趟: ", i + 1);
        printArray(arr, n);
    }
}

void insertionSort(int arr[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
        printf("第%d趟: ", i);
        printArray(arr, n);
    }
}

void shellSort(int arr[], int n) {
    int gap, i, j, temp;
    for (gap = n / 2; gap > 0; gap /= 2) {
        for (i = gap; i < n; i++) {
            temp = arr[i];
            j = i;
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
        printf("增量=%d: ", gap);
        printArray(arr, n);
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    int temp;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    printf("基准=%d 分区后: ", pivot);
    printArray(arr, global_n);
    return i + 1;
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
        printf("归并[%d-%d]后: ", left, right);
        printArray(arr, global_n);
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    printf("初始建堆: ");
    printArray(arr, n);

    for (int i = n - 1; i > 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
        printf("交换调整后: ");
        printArray(arr, n);
    }
}

void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}
