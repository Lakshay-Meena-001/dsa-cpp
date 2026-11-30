
/*
08_Find_Fixed_Point_Binary_Search.cpp

Question:
Given a strictly increasing sorted array
with distinct integers, find an index i
such that arr[i] == i.

If no fixed point exists, return -1.

Input:
arr = [-10, -5, 0, 3, 7]

Output:
3
*/

#include <iostream>
#include <vector>
using namespace std;

int findFixedPoint(vector<int> &arr)
{
    int n = arr.size();

    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Fixed point found
        if (arr[mid] == mid)
        {
            return mid;
        }

        // Element is smaller than its index
        // Search right half
        else if (arr[mid] < mid)
        {
            low = mid + 1;
        }

        // Element is greater than its index
        // Search left half
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {-10, -5, 0, 3, 7};

    cout << findFixedPoint(arr);

    return 0;
}

/*
Pattern Used:
Binary Search + Index-Value Comparison.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Run loop while low <= high.
3. Calculate mid.
4. Compare arr[mid] with mid.
5. If arr[mid] == mid:
   - Fixed point found.
   - Return mid.
6. If arr[mid] < mid:
   - Left side cannot contain a fixed point.
   - Search right using low = mid + 1.
7. If arr[mid] > mid:
   - Right side cannot contain a fixed point.
   - Search left using high = mid - 1.
8. If search range becomes empty, return -1.

Dry Run:

arr = [-10, -5, 0, 3, 7]

Initial:
low = 0
high = 4

Iteration 1:

mid = 0 + (4 - 0) / 2
mid = 2

arr[mid] = 0

0 == 2? No.
0 < 2? Yes.

Left side cannot contain a fixed point.

low = mid + 1 = 3

Current range:
[3, 7]

Iteration 2:

low = 3
high = 4

mid = 3 + (4 - 3) / 2
mid = 3

arr[mid] = 3

3 == 3? Yes.

Fixed point found.

Return index = 3.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
