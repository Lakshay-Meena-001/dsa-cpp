
/*
02_Search_in_Rotated_Sorted_Array_II_LC_81.cpp

Question:
Rotated sorted array mein target present hai ya nahi check karo.

Input:
nums = [2, 5, 6, 0, 0, 1, 2]
target = 0

Output:
true
*/

#include <iostream>
#include <vector>
using namespace std;

bool search(vector<int> &nums, int target)
{
    int low = 0;
    int high = nums.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Target middle par mil gaya
        if (nums[mid] == target)
        {
            return true;
        }

        // Handle duplicate ambiguity
        if (nums[low] == nums[mid] &&
            nums[mid] == nums[high])
        {
            low++;
            high--;
        }

        // Check whether left half is sorted
        else if (nums[low] <= nums[mid])
        {
            // Check target in left sorted half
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
            // Check target in right sorted half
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

    return false;
}

int main()
{
    vector<int> nums = {2, 5, 6, 0, 0, 1, 2};
    int target = 0;

    cout << boolalpha << search(nums, target);

    return 0;
}

/*
Pattern Used:
Modified Binary Search with Duplicate Handling.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. If nums[mid] == target, return true.
4. If nums[low], nums[mid] and nums[high]
   are equal, increment low and decrement high.
5. Otherwise check whether left half is sorted.
6. If left is sorted:
   - Check target in left half's range.
   - If present, high = mid - 1.
   - Otherwise, low = mid + 1.
7. If left is not sorted, right half is sorted:
   - Check target in right half's range.
   - If present, low = mid + 1.
   - Otherwise, high = mid - 1.
8. Repeat until low > high.
9. Return false if target is not found.

Dry Run:

nums = [1, 0, 1, 1, 1]
target = 0

Iteration 1:
low = 0, mid = 2, high = 4

nums[low] = 1
nums[mid] = 1
nums[high] = 1

All three values are equal.

low++ = 1
high-- = 3

Iteration 2:
low = 1, mid = 2, high = 3

nums[mid] = 1

Left half is sorted:
nums[low] <= nums[mid]
0 <= 1

Check target range:
0 <= 0 && 0 < 1
True

Eliminate right half:
high = mid - 1 = 1

Iteration 3:
low = 1, mid = 1, high = 1

nums[mid] = 0

Target found.

Return true.

Time Complexity:
Average: O(log n)
Worst: O(n)

Space Complexity:
O(1)
*/
