
/*
01_Search_in_Rotated_Sorted_Array_LC_33.cpp

Question:
Rotated sorted array mein target ka index find karo.
Target nahi mile toh -1 return karo.

Input:
nums = [4, 5, 6, 7, 0, 1, 2]
target = 0

Output:
4
*/

#include <iostream>
#include <vector>
using namespace std;

int search(vector<int> &nums, int target)
{
    int low = 0;
    int high = nums.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Target middle par mil gaya
        if (nums[mid] == target)
        {
            return mid;
        }

        // Check whether left half is sorted
        if (nums[low] <= nums[mid])
        {
            // Target left sorted half ki range mein hai
            if (nums[low] <= target && target < nums[mid])
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }
        // Otherwise right half is sorted
        else
        {
            // Target right sorted half ki range mein hai
            if (nums[mid] < target && target <= nums[high])
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
    }

    return -1;
}

int main()
{
    vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
    int target = 0;

    cout << search(nums, target);

    return 0;
}

/*
Pattern Used:
Modified Binary Search on Rotated Sorted Array.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. If nums[mid] == target, return mid.
4. Check whether left half is sorted.
5. If left is sorted:
   - Check whether target lies in its range.
   - If yes, move high = mid - 1.
   - Otherwise, move low = mid + 1.
6. Otherwise, right half is sorted:
   - Check whether target lies in its range.
   - If yes, move low = mid + 1.
   - Otherwise, move high = mid - 1.
7. Repeat until low > high.
8. If target is not found, return -1.

Dry Run:

nums = [4, 5, 6, 7, 0, 1, 2]
target = 0

Iteration 1:
low = 0, high = 6
mid = 3
nums[mid] = 7

Left half is sorted:
nums[low] <= nums[mid]
4 <= 7

Check target range:
4 <= 0 && 0 < 7
False

Eliminate left half:
low = mid + 1 = 4

Iteration 2:
low = 4, high = 6
mid = 5
nums[mid] = 1

Left half is sorted:
nums[low] <= nums[mid]
0 <= 1

Check target range:
0 <= 0 && 0 < 1
True

Eliminate right half:
high = mid - 1 = 4

Iteration 3:
low = 4, high = 4
mid = 4
nums[mid] = 0

Target found.

Return 4.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
