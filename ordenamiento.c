#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// 1. Bubble Sort - O(n^2)
void bubbleSort(double arr[], long n) {
    for (long i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (long j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

// 2. Merge Sort - O(n log n)
void merge(double arr[], double temp[], long left, long mid, long right) {
    long i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; i++) arr[i] = temp[i];
}

void mergeSortRec(double arr[], double temp[], long left, long right) {
    if (left < right) {
        long mid = left + (right - left) / 2;
        mergeSortRec(arr, temp, left, mid);
        mergeSortRec(arr, temp, mid + 1, right);
        merge(arr, temp, left, mid, right);
    }
}

void mergeSort(double arr[], long n) {
    double *temp = (double *)malloc(n * sizeof(double));
    if (!temp) return;
    mergeSortRec(arr, temp, 0, n - 1);
    free(temp);
}

// 3. Tree Sort - O(n log n) promedio, O(n^2) peor caso
typedef struct Node {
    double key;
    struct Node *left, *right;
} Node;

Node* newNode(double item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->key = item;
    temp->left = temp->right = NULL;
    return temp;
}

Node* insert(Node* node, double key) {
    if (node == NULL) return newNode(key);
    if (key < node->key) node->left = insert(node->left, key);
    else node->right = insert(node->right, key);
    return node;
}

void storeSorted(Node* root, double arr[], long *i) {
    if (root != NULL) {
        storeSorted(root->left, arr, i);
        arr[(*i)++] = root->key;
        storeSorted(root->right, arr, i);
        free(root);
    }
}

void treeSort(double arr[], long n) {
    Node* root = NULL;
    for (long i = 0; i < n; i++) {
        root = insert(root, arr[i]);
    }
    long idx = 0;
    storeSorted(root, arr, &idx);
}

// 4. Heap Sort - O(n log n)
void heapify(double arr[], long n, long i) {
    long largest = i;
    long left = 2 * i + 1;
    long right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
    if (largest != i) {
        double swap = arr[i];
        arr[i] = arr[largest];
        arr[largest] = swap;
        heapify(arr, n, largest);
    }
}

void heapSort(double arr[], long n) {
    for (long i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (long i = n - 1; i > 0; i--) {
        double temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
}

// 5. Counting Sort adaptado a reales (rango 0.00 a 999.99 -> escala x100) - O(n + k)
void countingSort(double arr[], long n) {
    int max_val = 100000;
    long *count = (long *)calloc(max_val + 1, sizeof(long));
    double *output = (double *)malloc(n * sizeof(double));
    if (!count || !output) return;

    for (long i = 0; i < n; i++) {
        int idx = (int)(arr[i] * 100.0 + 0.5);
        count[idx]++;
    }
    for (int i = 1; i <= max_val; i++) {
        count[i] += count[i - 1];
    }
    for (long i = n - 1; i >= 0; i--) {
        int idx = (int)(arr[i] * 100.0 + 0.5);
        output[count[idx] - 1] = arr[i];
        count[idx]--;
    }
    memcpy(arr, output, n * sizeof(double));
    free(count);
    free(output);
}

void generarArreglo(double arr[], long n) {
    for (long i = 0; i < n; i++) {
        arr[i] = (rand() % 100000) / 100.0;
    }
}

int main() {
    srand(42);
    long tamanos[] = {100000, 1000000, 10000000, 100000000, 1000000000};
    int num_tamanos = 5;

    for (int t = 0; t < num_tamanos; t++) {
        long n = tamanos[t];
        printf("\n=== PRUEBA EN C PARA N = %ld ===\n", n);
        double *base = (double *)malloc(n * sizeof(double));
        double *copia = (double *)malloc(n * sizeof(double));
        if (!base || !copia) {
            printf("Memoria insuficiente (Out of Memory) para N = %ld\n", n);
            free(base); free(copia);
            continue;
        }
        generarArreglo(base, n);
        clock_t inicio, fin;

        if (n <= 100000) {
            memcpy(copia, base, n * sizeof(double));
            inicio = clock();
            bubbleSort(copia, n);
            fin = clock();
            printf("Bubble Sort:   %.4f s\n", (double)(fin - inicio) / CLOCKS_PER_SEC);
        } else {
            printf("Bubble Sort:   Omitido (Tiempo inviable > 1 hora)\n");
        }

        memcpy(copia, base, n * sizeof(double));
        inicio = clock();
        mergeSort(copia, n);
        fin = clock();
        printf("Merge Sort:    %.4f s\n", (double)(fin - inicio) / CLOCKS_PER_SEC);

        if (n <= 10000000) {
            memcpy(copia, base, n * sizeof(double));
            inicio = clock();
            treeSort(copia, n);
            fin = clock();
            printf("Tree Sort:     %.4f s\n", (double)(fin - inicio) / CLOCKS_PER_SEC);
        } else {
            printf("Tree Sort:     Omitido (Desbordamiento de memoria en nodos)\n");
        }

        memcpy(copia, base, n * sizeof(double));
        inicio = clock();
        heapSort(copia, n);
        fin = clock();
        printf("Heap Sort:     %.4f s\n", (double)(fin - inicio) / CLOCKS_PER_SEC);

        memcpy(copia, base, n * sizeof(double));
        inicio = clock();
        countingSort(copia, n);
        fin = clock();
        printf("Counting Sort: %.4f s\n", (double)(fin - inicio) / CLOCKS_PER_SEC);

        free(base);
        free(copia);
    }
    return 0;
}
