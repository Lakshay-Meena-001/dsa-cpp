/*
Question:
Given an array, check whether it is sorted in non-decreasing
(ascending) order using recursion.

Input:
arr = {10, 20, 30, 40, 50}

Output:
Array is sorted

Approach:
1. Start from index 0.
2. Compare the current element with the next element.
3. If arr[index] > arr[index + 1], the array is not sorted.
4. Otherwise, recursively check the remaining array.
5. If all adjacent pairs are in sorted order, return true.
*/

#include <iostream>
#include <vector>
using namespace std;

// Function to check whether the array is sorted
bool isSorted(vector<int> &arr, int index)
{
    // Base Case: Only one element remains
    // A single element is always sorted
    if (index == arr.size() - 1)
    {
        return true;
    }

    // Check whether the current pair is out of order
    if (arr[index] > arr[index + 1])
    {
        return false;
    }

    // Recursive Call: Check the remaining array
    return isSorted(arr, index + 1);
}

int main()
{
    vector<int> arr = {10, 20, 30, 40, 50};

    // An empty array or single-element array is sorted
    if (arr.size() <= 1)
    {
        cout << "Array is sorted" << endl;
        return 0;
    }

    // Initial Recursive Call
    bool result = isSorted(arr, 0);

    // Print the result
    if (result)
    {
        cout << "Array is sorted" << endl;
    }
    else
    {
        cout << "Array is not sorted" << endl;
    }

    return 0;
}

/*
THEORY

Pattern Used:
1. Linear Recursion
2. Index as State
3. Adjacent Element Comparison
4. Boolean Recursion
5. Early Stopping
6. Return Propagation

Dry Run:

arr = {10, 20, 30, 40, 50}

Initial Call:
isSorted(arr, 0)

Call Flow:

index = 0
Compare arr[0] and arr[1]
10 > 20 ? No

Recursive Call:
isSorted(arr, 1)


index = 1
Compare arr[1] and arr[2]
20 > 30 ? No

Recursive Call:
isSorted(arr, 2)


index = 2
Compare arr[2] and arr[3]
30 > 40 ? No

Recursive Call:
isSorted(arr, 3)


index = 3
Compare arr[3] and arr[4]
40 > 50 ? No

Recursive Call:
isSorted(arr, 4)


index = 4
Base Case:
index == arr.size() - 1

Return true.


Return Journey:

isSorted(arr, 4) -> true
isSorted(arr, 3) -> true
isSorted(arr, 2) -> true
isSorted(arr, 1) -> true
isSorted(arr, 0) -> true

Final Answer:
true


Important Observations:

1. We compare adjacent elements:
   arr[index] and arr[index + 1].

2. If arr[index] > arr[index + 1],
   the ascending order is violated.

3. We immediately return false.
   There is no need to check the remaining elements.

4. If no violation is found, recursion reaches
   the base case and returns true.

5. We use > instead of >= because duplicate
   elements are allowed in non-decreasing order.

6. For strictly increasing order, use >= instead.

7. Empty and single-element arrays are sorted.
   The driver handles both cases separately.


Time Complexity:

Best Case: O(1)
If the first adjacent pair violates sorted order.

Worst Case: O(N)
If the entire array must be checked.

Auxiliary Space Complexity:

O(N) in the worst case due to recursive stack frames.

Array Modification:
No. The original array remains unchanged.

========================================
*/