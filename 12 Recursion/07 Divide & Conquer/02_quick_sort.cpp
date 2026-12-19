
/*
    Question:
    Sort an array in ascending order using Quick Sort.

    Input:
    arr = {8, 3, 5, 1, 9, 2, 7, 4}

    Output:
    {1, 2, 3, 4, 5, 7, 8, 9}

    Partition Scheme:
    Lomuto Partition Scheme

    Pivot:
    Last element of the current range.
*/

#include <bits/stdc++.h>
using namespace std;

// Partition the array around the last element
int partition(vector<int> &arr, int low, int high)
{
    // Select the last element as pivot
    int pivot = arr[high];

    // Boundary of elements smaller than or equal to pivot
    int i = low - 1;

    // Traverse all elements except the pivot
    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;

            swap(arr[i], arr[j]);
        }
    }

    // Place pivot at its correct sorted position
    swap(arr[i + 1], arr[high]);

    // Return the final pivot index
    return i + 1;
}

// Recursive Quick Sort
void quickSort(vector<int> &arr, int low, int high)
{
    // Base Case
    if (low >= high)
        return;

    // Partition the current range
    int pivotIndex = partition(arr, low, high);

    // Sort the left partition
    quickSort(arr, low, pivotIndex - 1);

    // Sort the right partition
    quickSort(arr, pivotIndex + 1, high);
}

int main()
{
    vector<int> arr = {8, 3, 5, 1, 9, 2, 7, 4};

    cout << "Original Array: ";

    for (int x : arr)
        cout << x << " ";

    cout << "\n";

    if (!arr.empty())
    {
        quickSort(arr, 0, (int)arr.size() - 1);
    }

    cout << "Sorted Array: ";

    for (int x : arr)
        cout << x << " ";

    cout << "\n";

    return 0;
}

/*
    THEORY BLOCK

    1. Pattern Used:
       Divide and Conquer.

    2. Pivot Selection:
       Last element of the current range.

    3. Partition Scheme:
       Lomuto Partition Scheme.

    4. Partition Responsibility:
       Elements <= pivot are placed on the left.
       Elements > pivot are placed on the right.
       Pivot reaches its final sorted position.

    5. Base Case:
       if (low >= high)
       Empty or single-element ranges need no sorting.

    6. Recursive Calls:
       quickSort(arr, low, pivotIndex - 1);
       quickSort(arr, pivotIndex + 1, high);

    7. Combine:
       No separate merge operation is required.
       Partitioning places the pivot correctly.

    8. Time Complexity:

       Best Case:
       O(n log n)

       Average Case:
       O(n log n)

       Worst Case:
       O(n^2)

    9. Auxiliary Space:

       Average recursion stack: O(log n)
       Worst recursion stack: O(n)

       Partitioning itself uses O(1) extra space.

    10. Stability:
        Not stable.

    11. Important Observations:

        - Original array is modified.
        - Pivot is excluded from subsequent calls.
        - Partition quality affects performance.
        - Already sorted input with last-element
          pivot causes worst-case behavior.
        - Randomized pivot selection can improve
          expected performance.
*/
