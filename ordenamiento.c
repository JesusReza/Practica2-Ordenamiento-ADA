import random
import time
import tracemalloc
import sys

sys.setrecursionlimit(200000)

# 1. Bubble Sort - O(n^2)
def bubble_sort(arr):
    n = len(arr)
    for i in range(n - 1):
        swapped = False
        for j in range(n - i - 1):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
                swapped = True
        if not swapped:
            break

# 2. Merge Sort - O(n log n)
def merge_sort(arr):
    if len(arr) > 1:
        mid = len(arr) // 2
        L = arr[:mid]
        R = arr[mid:]
        merge_sort(L)
        merge_sort(R)
        i = j = k = 0
        while i < len(L) and j < len(R):
            if L[i] <= R[j]:
                arr[k] = L[i]
                i += 1
            else:
                arr[k] = R[j]
                j += 1
            k += 1
        while i < len(L):
            arr[k] = L[i]
            i += 1
            k += 1
        while j < len(R):
            arr[k] = R[j]
            j += 1
            k += 1

# 3. Tree Sort - O(n log n) promedio
class Node:
    __slots__ = ['key', 'left', 'right']
    def __init__(self, key):
        self.key = key
        self.left = None
        self.right = None

def tree_sort(arr):
    if not arr:
        return
    root = Node(arr[0])
    for key in arr[1:]:
        curr = root
        while True:
            if key < curr.key:
                if curr.left is None:
                    curr.left = Node(key)
                    break
                curr = curr.left
            else:
                if curr.right is None:
                    curr.right = Node(key)
                    break
                curr = curr.right
    stack = []
    curr = root
    idx = 0
    while stack or curr:
        while curr:
            stack.append(curr)
            curr = curr.left
        curr = stack.pop()
        arr[idx] = curr.key
        idx += 1
        curr = curr.right

# 4. Heap Sort - O(n log n)
def heapify(arr, n, i):
    largest = i
    l = 2 * i + 1
    r = 2 * i + 2
    if l < n and arr[l] > arr[largest]:
        largest = l
    if r < n and arr[r] > arr[largest]:
        largest = r
    if largest != i:
        arr[i], arr[largest] = arr[largest], arr[i]
        heapify(arr, n, largest)

def heap_sort(arr):
    n = len(arr)
    for i in range(n // 2 - 1, -1, -1):
        heapify(arr, n, i)
    for i in range(n - 1, 0, -1):
        arr[i], arr[0] = arr[0], arr[i]
        heapify(arr, i, 0)

# 5. Counting Sort (escalado x100 para reales de 2 decimales) - O(n + k)
def counting_sort(arr):
    max_val = 100000
    count = [0] * (max_val + 1)
    output = [0.0] * len(arr)
    for num in arr:
        count[int(round(num * 100))] += 1
    for i in range(1, max_val + 1):
        count[i] += count[i - 1]
    for num in reversed(arr):
        idx = int(round(num * 100))
        output[count[idx] - 1] = num
        count[idx] -= 1
    arr[:] = output

def evaluar(nombre, func, base):
    copia = base.copy()
    tracemalloc.start()
    t0 = time.perf_counter()
    func(copia)
    t1 = time.perf_counter()
    _, pico_mem = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    print(f"{nombre:15} | Tiempo: {t1 - t0:8.4f} s | Memoria extra: {pico_mem / (1024*1024):6.2f} MB")

if __name__ == "__main__":
    random.seed(42)
    tamanos = [100000, 1000000, 10000000, 100000000, 1000000000]
    for n in tamanos:
        print(f"\n=== PRUEBA EN PYTHON PARA N = {n} ===")
        if n >= 100000000:
            print("Memoria insuficiente (Out of Memory en listas de Python) para este tamaño.")
            continue
        base = [round(random.uniform(0, 999.99), 2) for _ in range(n)]
        if n <= 100000:
            evaluar("Bubble Sort", bubble_sort, base)
        else:
            print("Bubble Sort     | Omitido (Tiempo inviable)")
        evaluar("Merge Sort", merge_sort, base)
        if n <= 1000000:
            evaluar("Tree Sort", tree_sort, base)
        else:
            print("Tree Sort       | Omitido (Consumo excesivo de RAM)")
        evaluar("Heap Sort", heap_sort, base)
        evaluar("Counting Sort", counting_sort, base)
