
/*
03_Find_Minimum_in_Rotated_Sorted_Array_LC_153.cpp

Question:
Rotated sorted array ka minimum element find karo.

Input:
nums = [4, 5, 6, 7, 0, 1, 2]

Output:
0
*/

#include <iostream>
#include <vector>
using namespace std;

int findMin(vector<int> &nums)
{
    int low = 0;
    int high = nums.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        // Minimum is in the right half
        if (nums[mid] > nums[high])
        {
            low = mid + 1;
        }
        // Minimum is at mid or in the left half
        else
        {
            high = mid;
        }
    }

    return nums[low];
}

int main()
{
    vector<int> nums = {4, 5, 6, 7, 0, 1, 2};

    cout << findMin(nums);

    return 0;
}

/*
Pattern Used:
Modified Binary Search on Rotated Sorted Array.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. Compare nums[mid] with nums[high].
4. If nums[mid] > nums[high]:
   - Minimum is in the right half.
   - Update low = mid + 1.
5. Otherwise:
   - Minimum is at mid or in the left half.
   - Update high = mid.
6. Repeat until low == high.
7. Return nums[low].

Dry Run:

nums = [4, 5, 6, 7, 0, 1, 2]

Iteration 1:
low = 0, high = 6
mid = 3

nums[mid] = 7
nums[high] = 2

7 > 2

Minimum is in right half.
low = mid + 1 = 4

Iteration 2:
low = 4, high = 6
mid = 5

nums[mid] = 1
nums[high] = 2

1 <= 2

Minimum is at mid or left side.
high = mid = 5

Iteration 3:
low = 4, high = 5
mid = 4

nums[mid] = 0
nums[high] = 1

0 <= 1

high = mid = 4

Now:
low = 4
high = 4

Loop ends.

Return nums[4] = 0.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
