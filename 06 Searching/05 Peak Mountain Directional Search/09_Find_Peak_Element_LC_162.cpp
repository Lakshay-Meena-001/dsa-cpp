
/*
26_Find_Peak_Element_LC_162.cpp

Question:
Given an array nums, find any one peak element
and return its index.

A peak element is strictly greater than its neighbours.

Input:
nums = [1, 2, 3, 1]

Output:
2
*/

#include <iostream>
#include <vector>
using namespace std;

int findPeakElement(vector<int>& nums)
{
    int low = 0;
    int high = nums.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        // Uphill direction: peak is on the right
        if (nums[mid] < nums[mid + 1])
        {
            low = mid + 1;
        }
        // Downhill direction: peak is at mid or on the left
        else
        {
            high = mid;
        }
    }

    return low;
}

int main()
{
    vector<int> nums = {1, 2, 3, 1};

    cout << findPeakElement(nums);

    return 0;
}

/*
Pattern Used:
Binary Search on Peak / Directional Search.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Run loop while low < high.
3. Calculate mid = low + (high - low) / 2.
4. Compare nums[mid] with nums[mid + 1].
5. If nums[mid] < nums[mid + 1]:
   - We are moving uphill.
   - A peak is guaranteed on the right.
   - Update low = mid + 1.
6. Otherwise:
   - We are moving downhill.
   - Peak can be at mid or on the left.
   - Update high = mid.
7. When low == high, return low.

Dry Run:

nums = [1, 2, 3, 1]

Initial:
low = 0
high = 3

Iteration 1:

mid = 0 + (3 - 0) / 2
mid = 1

nums[mid] = 2
nums[mid + 1] = 3

2 < 3? Yes.

We are moving uphill.
Peak is guaranteed on the right.

low = mid + 1
low = 2

Current range:
[3, 1]

low = 2
high = 3

Iteration 2:

mid = 2 + (3 - 2) / 2
mid = 2

nums[mid] = 3
nums[mid + 1] = 1

3 < 1? No.

We are moving downhill.
Peak can be at mid or on the left.

high = mid
high = 2

Current range:
[3]

low = 2
high = 2

Loop stops because low == high.

Return index = 2.

Peak Element = nums[2] = 3.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
