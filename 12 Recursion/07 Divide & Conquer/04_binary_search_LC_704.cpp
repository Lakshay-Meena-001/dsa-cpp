
/*
    Question:
    Binary Search

    LeetCode: 704

    Given a sorted array of distinct integers
    and a target, return its index if found.
    Otherwise return -1.

    Example:

    Input:
    nums = {-1, 0, 3, 5, 9, 12}
    target = 9

    Output:
    4

    Pattern:
    Divide and Conquer
    Search Space Reduction
*/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    // Recursive Binary Search
    int binarySearch(
        vector<int> &nums,
        int target,
        int low,
        int high)
    {
        // Base Case 1:
        // Search range becomes empty
        if (low > high)
        {
            return -1;
        }

        // Calculate middle index safely
        int mid = low + (high - low) / 2;

        // Base Case 2:
        // Target found
        if (nums[mid] == target)
        {
            return mid;
        }

        // Recursive Call 1:
        // Target may exist in the right half
        else if (nums[mid] < target)
        {
            return binarySearch(
                nums,
                target,
                mid + 1,
                high);
        }

        // Recursive Call 2:
        // Target may exist in the left half
        else
        {
            return binarySearch(
                nums,
                target,
                low,
                mid - 1);
        }
    }

public:
    int search(vector<int> &nums, int target)
    {
        int low = 0;
        int high = (int)nums.size() - 1;

        return binarySearch(
            nums,
            target,
            low,
            high);
    }
};

int main()
{
    Solution obj;

    vector<int> nums = {-1, 0, 3, 5, 9, 12};

    int target = 9;

    int answer = obj.search(nums, target);

    cout << "Target: " << target << "\n";

    cout << "Index: " << answer << "\n";

    return 0;
}

/*
    THEORY BLOCK

    1. Pattern:
       Divide and Conquer
       Search Space Reduction

    2. State Design:
       binarySearch(nums, target, low, high)

       low and high represent the current
       valid search range.

    3. Divide:
       Calculate mid = low + (high - low) / 2.

    4. Conquer:
       If nums[mid] < target:
           Search right half.

       If nums[mid] > target:
           Search left half.

    5. Base Cases:

       A. low > high:
          Target does not exist.
          Return -1.

       B. nums[mid] == target:
          Target found.
          Return mid.

    6. Recursive Calls:

       Right:
       binarySearch(nums, target, mid + 1, high)

       Left:
       binarySearch(nums, target, low, mid - 1)

    7. Return Propagation:
       Directly return the recursive call result.
       No combine operation is required.

    8. Time Complexity:

       T(n) = T(n / 2) + O(1)

       Best Case: O(1)
       Average Case: O(log n)
       Worst Case: O(log n)

    9. Auxiliary Space:

       Recursive call stack: O(log n)
       Array is not modified.

    10. Important Observations:

        - Input must be sorted.
        - Only one half is searched per call.
        - mid is excluded from the next range.
        - Use mid + 1 and mid - 1.
        - Use low > high as the empty-range condition.
        - This implementation uses inclusive bounds.
*/
