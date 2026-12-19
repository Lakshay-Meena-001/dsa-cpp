
/*
    Question:
    Sort an array in ascending order using Merge Sort.

    Input:
    arr = {8, 3, 5, 1, 9, 2, 7, 4}

    Output:
    {1, 2, 3, 4, 5, 7, 8, 9}
*/

#include <bits/stdc++.h>
using namespace std;

// Merge two sorted subarrays
// First subarray:  arr[low ... mid]
// Second subarray: arr[mid + 1 ... high]

void merge(vector<int> &arr, int low, int mid, int high)
{
    vector<int> temp;

    int i = low;
    int j = mid + 1;

    // Compare elements from both sorted halves
    while (i <= mid && j <= high)
    {
        if (arr[i] <= arr[j])
        {
            temp.push_back(arr[i]);
            i++;
        }
        else
        {
            temp.push_back(arr[j]);
            j++;
        }
    }

    // Copy remaining elements from left half
    while (i <= mid)
    {
        temp.push_back(arr[i]);
        i++;
    }

    // Copy remaining elements from right half
    while (j <= high)
    {
        temp.push_back(arr[j]);
        j++;
    }

    // Copy merged elements back into original array
    for (int k = 0; k < (int)temp.size(); k++)
    {
        arr[low + k] = temp[k];
    }
}

// Recursive Merge Sort
void mergeSort(vector<int> &arr, int low, int high)
{
    // Base Case
    if (low >= high)
        return;

    // Divide
    int mid = low + (high - low) / 2;

    // Conquer: Sort left half
    mergeSort(arr, low, mid);

    // Conquer: Sort right half
    mergeSort(arr, mid + 1, high);

    // Combine: Merge both sorted halves
    merge(arr, low, mid, high);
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
        mergeSort(arr, 0, (int)arr.size() - 1);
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

    2. Divide:
       Divide the current array range into two halves.

    3. Conquer:
       Recursively sort both halves.

    4. Combine:
       Merge both sorted halves into one sorted range.

    5. Base Case:
       if (low >= high)
       A range containing zero or one element
       is already sorted.

    6. Recursive Calls:
       mergeSort(arr, low, mid);
       mergeSort(arr, mid + 1, high);

    7. Merge:
       Compare the smallest remaining elements
       of both sorted halves and copy the smaller
       element into a temporary array.

    8. Time Complexity:
       Divide: O(1)
       Two recursive calls: 2T(n/2)
       Merge: O(n)

       Recurrence:
       T(n) = 2T(n/2) + O(n)

       Best Case:    O(n log n)
       Average Case: O(n log n)
       Worst Case:   O(n log n)

    9. Auxiliary Space Complexity:
       Temporary array: O(n)
       Recursion stack: O(log n)

       Overall auxiliary space: O(n)

    10. Stability:
        Stable sorting algorithm.
        Using <= during comparison preserves
        the relative order of equal elements.

    11. Important Observations:
        - Original array is modified.
        - Merge operation requires sorted halves.
        - Every level processes O(n) elements.
        - Number of levels is O(log n).
        - Standard implementation is not in-place.
*/
