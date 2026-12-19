
/*
    Question:
    Maximum Subarray

    LeetCode: 53

    Given an integer array, find the contiguous
    subarray having the largest sum.

    Return the maximum sum.

    Example:

    Input:
    {-2, 1, -3, 4, -1, 2, 1, -5, 4}

    Output:
    6

    Maximum subarray:
    {4, -1, 2, 1}

    Pattern:
    Divide and Conquer
*/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    // Find maximum subarray sum crossing the middle
    int maxCrossingSum(
        vector<int> &nums, int low, int mid, int high)
    {
        // Find maximum suffix sum in the left half
        int leftSum = INT_MIN;
        int sum = 0;

        for (int i = mid; i >= low; i--)
        {
            sum += nums[i];

            leftSum = max(leftSum, sum);
        }

        // Find maximum prefix sum in the right half
        int rightSum = INT_MIN;
        sum = 0;

        for (int i = mid + 1; i <= high; i++)
        {
            sum += nums[i];

            rightSum = max(rightSum, sum);
        }

        // Combine both sides
        return leftSum + rightSum;
    }

    // Recursive Divide and Conquer function
    int solve(
        vector<int> &nums,
        int low,
        int high)
    {
        // Base Case:
        // Only one element exists in the range
        if (low == high)
        {
            return nums[low];
        }

        // Divide the range into two halves
        int mid = low + (high - low) / 2;

        // Recursive Call 1:
        // Maximum subarray in the left half
        int leftMax = solve(nums, low, mid);

        // Recursive Call 2:
        // Maximum subarray in the right half
        int rightMax = solve(nums, mid + 1, high);

        // Combine:
        // Maximum subarray crossing the middle
        int crossMax = maxCrossingSum(nums, low, mid, high);

        // Return the best of all three possibilities
        return max({leftMax, rightMax, crossMax});
    }

public:
    int maxSubArray(vector<int> &nums)
    {
        return solve(nums, 0, (int)nums.size() - 1);
    }
};

int main()
{
    Solution obj;

    vector<int> nums = {-2, 1, -3, 4, -1, 2, 1, -5, 4};

    int answer = obj.maxSubArray(nums);

    cout << "Maximum Subarray Sum: " << answer << "\n";

    return 0;
}

/*
    THEORY BLOCK

    1. Pattern:
       Divide and Conquer.

    2. State Design:
       solve(nums, low, high)

       Returns the maximum contiguous subarray
       sum within the given range.

    3. Base Case:
       If low == high, return nums[low].

    4. Divide:
       mid = low + (high - low) / 2.

    5. Conquer:
       Find maximum sum in:
       - Left half
       - Right half

    6. Combine:
       Find maximum crossing subarray.

       Crossing sum =
       Maximum left suffix + Maximum right prefix.

    7. Final Answer:
       max(leftMax, rightMax, crossMax).

    8. Recurrence:
       T(n) = 2T(n/2) + O(n).

    9. Time Complexity:
       Best, Average and Worst = O(n log n).

    10. Auxiliary Space:
        Recursive stack = O(log n).

        Crossing calculation uses O(1)
        additional space.

    11. Important Observations:
        - Subarray must be contiguous.
        - All three possible locations must be checked.
        - Crossing subarray must include both halves.
        - Use INT_MIN for negative-only ranges.
        - Do not return zero for the base case.
        - Input array is not modified.
*/
