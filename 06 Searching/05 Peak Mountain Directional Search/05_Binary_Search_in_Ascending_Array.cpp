
/*
05_Binary_Search_in_Ascending_Array.cpp

Question:
Given an ascending sorted array and a target,
find the target index.
If target is not present, return -1.

Input:
arr = [2, 5, 8, 12, 16, 23, 38, 45]
target = 23

Output:
5
*/

#include <iostream>
#include <vector>
using namespace std;

int binarySearch(vector<int>& arr, int target)
{
    int n = arr.size();

    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Target found at middle index
        if (arr[mid] == target)
        {
            return mid;
        }

        // Target is greater, search right half
        else if (arr[mid] < target)
        {
            low = mid + 1;
        }

        // Target is smaller, search left half
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 45};
    int target = 23;

    cout << binarySearch(arr, target);

    return 0;
}

/*
Pattern Used:
Binary Search on Ascending Sorted Array.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Run loop while low <= high.
3. Calculate mid = low + (high - low) / 2.
4. If arr[mid] == target:
   - Return mid.
5. If arr[mid] < target:
   - Target can only be on the right side.
   - Update low = mid + 1.
6. Otherwise:
   - Target can only be on the left side.
   - Update high = mid - 1.
7. If search range becomes empty, return -1.

Dry Run:

arr = [2, 5, 8, 12, 16, 23, 38, 45]
target = 23

Initial:
low = 0
high = 7

Iteration 1:

mid = 0 + (7 - 0) / 2
mid = 3

arr[mid] = 12

12 == 23? No.
12 < 23? Yes.

Search right half.

low = mid + 1 = 4

Current range:
[16, 23, 38, 45]

Iteration 2:

low = 4
high = 7

mid = 4 + (7 - 4) / 2
mid = 5

arr[mid] = 23

23 == 23? Yes.

Target found.

Return index = 5.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
