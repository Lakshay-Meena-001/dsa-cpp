
/*
27_Peak_Index_in_a_Mountain_Array_LC_852.cpp

Question:
Given a valid Mountain Array, find its peak index.

Input:
arr = [0, 2, 5, 3, 1]

Output:
2
*/

#include <iostream>
#include <vector>
using namespace std;

int peakIndexInMountainArray(vector<int>& arr)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        // Increasing direction: peak is on the right
        if (arr[mid] < arr[mid + 1])
        {
            low = mid + 1;
        }
        // Decreasing direction: peak is at mid or on the left
        else
        {
            high = mid;
        }
    }

    return low;
}

int main()
{
    vector<int> arr = {0, 2, 5, 3, 1};

    cout << peakIndexInMountainArray(arr);

    return 0;
}

/*
Pattern Used:
Binary Search on Mountain Peak / Directional Search.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Run loop while low < high.
3. Calculate mid.
4. Compare arr[mid] with arr[mid + 1].
5. If arr[mid] < arr[mid + 1]:
   - We are on the increasing slope.
   - Peak is on the right.
   - Update low = mid + 1.
6. Otherwise:
   - We are on the decreasing slope or at the peak.
   - Peak is at mid or on the left.
   - Update high = mid.
7. When low == high, return low.

Dry Run:

arr = [0, 2, 5, 3, 1]

Initial:
low = 0
high = 4

Iteration 1:

mid = 0 + (4 - 0) / 2
mid = 2

arr[mid] = 5
arr[mid + 1] = 3

5 < 3? No.

We are on the decreasing slope.
Peak can be at mid or on the left.

high = mid = 2

Current range:
[0, 2, 5]

Iteration 2:

low = 0
high = 2

mid = 0 + (2 - 0) / 2
mid = 1

arr[mid] = 2
arr[mid + 1] = 5

2 < 5? Yes.

We are on the increasing slope.
Peak is on the right.

low = mid + 1
low = 2

Now:
low = 2
high = 2

Loop stops.

Return index = 2.

Peak Element = arr[2] = 5.

Time Complexity: O(log n)
Space Complexity: O(1)
*/

