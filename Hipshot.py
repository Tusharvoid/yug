# Heapify subtree rooted at index i (max-heap), n = heap size
def heapify(arr, n, i):
    while True:
        largest = i
        l = 2 * i + 1          # left child
        r = 2 * i + 2          # right child

        if l < n and arr[l] > arr[largest]:
            largest = l
        if r < n and arr[r] > arr[largest]:
            largest = r

        if largest == i:
            break

        arr[i], arr[largest] = arr[largest], arr[i]
        i = largest


# Main function to do heap sort
def heapSort(arr):
    n = len(arr)

    # Build max heap
    for i in range(n // 2 - 1, -1, -1):
        heapify(arr, n, i)

    # Extract elements one by one
    for i in range(n - 1, 0, -1):
        arr[0], arr[i] = arr[i], arr[0]   # move root to end
        heapify(arr, i, 0)                # heapify reduced heap


def printArray(arr):
    for i in arr:
        print(i, end=" ")
    print()


# Driver code
arr = [9, 4, 3, 8, 10, 2, 5]
heapSort(arr)
print("Sorted array is")
printArray(arr)