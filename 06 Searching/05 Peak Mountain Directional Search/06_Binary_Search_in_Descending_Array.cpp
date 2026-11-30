
/*
06_Binary_Search_in_Descending_Array.cpp

Question:
Given a descending sorted array and a target,
find the target index.
If target is not present, return -1.

Input:
arr = [90, 70, 50, 30, 20, 10]
target = 20

Output:
4
*/

#include <iostream>
#include <vector>
using namespace std;

int binarySearch(vector<int> &arr, int target)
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

        // Target is smaller, search right half
        else if (arr[mid] > target)
        {
            low = mid + 1;
        }

        // Target is greater, search left half
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {90, 70, 50, 30, 20, 10};
    int target = 20;

    cout << binarySearch(arr, target);

    return 0;
}

/*
Pattern Used:
Binary Search on Descending Sorted Array.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Run loop while low <= high.
3. Calculate mid.
4. If arr[mid] == target:
   - Return mid.
5. If arr[mid] > target:
   - Target can be on the right side.
   - Update low = mid + 1.
6. Otherwise:
   - Target can be on the left side.
   - Update high = mid - 1.
7. If target is not found, return -1.

Dry Run:

arr = [90, 70, 50, 30, 20, 10]
target = 20

Initial:
low = 0
high = 5

Iteration 1:

mid = 0 + (5 - 0) / 2
mid = 2

arr[mid] = 50

50 == 20? No.
50 > 20? Yes.

Descending array mein smaller elements right side par hain.

low = mid + 1 = 3

Current range:
[30, 20, 10]

Iteration 2:

low = 3
high = 5

mid = 3 + (5 - 3) / 2
mid = 4

arr[mid] = 20

20 == 20? Yes.

Target found.

Return index = 4.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
