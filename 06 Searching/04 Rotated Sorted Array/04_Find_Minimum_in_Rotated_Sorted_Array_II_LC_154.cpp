
/*
04_Find_Minimum_in_Rotated_Sorted_Array_II_LC_154.cpp

Question:
Rotated sorted array mein duplicates allowed hain.
Minimum element find karo.

Input:
nums = [3, 3, 3, 1, 3]

Output:
1
*/

#include <iostream>
#include <vector>
using namespace std;

int findMin(vector<int>& nums)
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
        else if (nums[mid] < nums[high])
        {
            high = mid;
        }
        // Equal values create ambiguity
        else
        {
            high--;
        }
    }

    return nums[low];
}

int main()
{
    vector<int> nums = {3, 3, 3, 1, 3};

    cout << findMin(nums);

    return 0;
}

/*
Pattern Used:
Modified Binary Search with Duplicate Handling.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. Compare nums[mid] with nums[high].
4. If nums[mid] > nums[high]:
   - Minimum is in right half.
   - Update low = mid + 1.
5. If nums[mid] < nums[high]:
   - Minimum is at mid or in left half.
   - Update high = mid.
6. If both are equal:
   - Reduce high by one.
7. Repeat until low == high.
8. Return nums[low].

Dry Run:

nums = [3, 3, 3, 1, 3]

Iteration 1:
low = 0, high = 4
mid = 2

nums[mid] = 3
nums[high] = 3

Equal values.
high = 3

Iteration 2:
low = 0, high = 3
mid = 1

nums[mid] = 3
nums[high] = 1

3 > 1

Minimum is in right half.
low = 2

Iteration 3:
low = 2, high = 3
mid = 2

nums[mid] = 3
nums[high] = 1

3 > 1

low = 3

Now:
low = 3
high = 3

Loop ends.

Return nums[3] = 1.

Time Complexity:
Average: O(log n)
Worst: O(n)

Space Complexity:
O(1)
*/
