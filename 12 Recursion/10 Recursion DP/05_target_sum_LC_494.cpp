/*
Question:
You are given an integer array nums and an integer target.

You need to assign either '+' or '-' before every
element in the array.

Return the number of different expressions
that evaluate to the given target.

Input:
nums = [1, 1, 1, 1, 1]
target = 3

Output:
5

Explanation:
There are five ways to assign signs:

+1 +1 +1 +1 -1 = 3
+1 +1 +1 -1 +1 = 3
+1 +1 -1 +1 +1 = 3
+1 -1 +1 +1 +1 = 3
-1 +1 +1 +1 +1 = 3

Approach:
1. Use an index i to represent the current array element.
2. Maintain currentSum to store the sum formed so far.
3. At every element, explore two choices:
   a. Add the current element.
   b. Subtract the current element.
4. Move to the next index after making a choice.
5. When all elements are processed, check whether
   currentSum equals target.
6. Count all valid expressions.
7. Store calculated states in a 2D memoization table.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    vector<vector<int>> dp;

    int offset;
    int targetValue;

    // Returns the number of ways to reach the target
    // starting from index i with the current sum.
    int solve(int i, int currentSum, vector<int> &nums)
    {
        int n = nums.size();

        // Base Case:
        // All array elements have been processed.
        // Check whether the formed sum equals target.
        if (i == n)
        {
            return currentSum == targetValue;
        }

        // Convert the possibly negative currentSum
        // into a valid non-negative DP column index.
        int column = currentSum + offset;

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[i][column] != -1)
        {
            return dp[i][column];
        }

        // Choice 1:
        // Assign a positive sign to the current element.
        int add = solve(i + 1, currentSum + nums[i], nums);

        // Choice 2:
        // Assign a negative sign to the current element.
        int subtract = solve(i + 1, currentSum - nums[i], nums);

        // Count all valid expressions from both choices.
        int answer = add + subtract;

        // Store the result of the current state.
        dp[i][column] = answer;

        return dp[i][column];
    }

public:
    int findTargetSumWays(vector<int> &nums, int target)
    {
        int n = nums.size();

        // Calculate the maximum possible absolute sum.
        int totalSum = 0;

        for (int num : nums)
        {
            totalSum += num;
        }

        // No expression can produce a sum whose
        // absolute value exceeds totalSum.
        if (target > totalSum || target < -totalSum)
        {
            return 0;
        }

        targetValue = target;

        // Offset converts negative sums into
        // valid non-negative DP indices.
        offset = totalSum;

        // Possible current sums range from:
        // -totalSum to +totalSum.
        //
        // Therefore, the number of columns is:
        // 2 * totalSum + 1.
        dp.assign(
            n,
            vector<int>(2 * totalSum + 1, -1));

        return solve(0, 0, nums);
    }
};

int main()
{
    Solution solution;

    vector<int> nums = {1, 1, 1, 1, 1};
    int target = 3;

    int result = solution.findTargetSumWays(nums, target);

    cout << "Input Array: ";

    for (int num : nums)
    {
        cout << num << " ";
    }

    cout << endl;

    cout << "Target: " << target << endl;

    cout << "Number of Expressions: "
         << result << endl;

    return 0;
}

/*
THEORY: TARGET SUM (LC 494)

1. Pattern:
   Include/Exclude Recursion +
   Counting Problem +
   Overlapping Subproblems +
   2D Memoization (Top-Down DP).

2. Recursive State:

   solve(i, currentSum)

   i = Current array index.
   currentSum = Sum formed using previously
                processed array elements.

   Contract:
   Returns the number of ways to assign signs
   to the remaining elements such that the
   final sum equals target.

3. Base Case:

   If i == n:

       Return currentSum == target.

   All elements have been processed.

   If the formed sum equals target:
       Return 1.

   Otherwise:
       Return 0.

4. Recursive Choices:

   Choice A: Assign Positive Sign.

       solve(i + 1, currentSum + nums[i])

   Choice B: Assign Negative Sign.

       solve(i + 1, currentSum - nums[i])

   Both choices process the next array element.

5. Recursive Relation:

   solve(i, currentSum) =

       solve(i + 1, currentSum + nums[i])
       +
       solve(i + 1, currentSum - nums[i])

   We add both results because the problem
   asks for the total number of valid expressions.

6. Why Two Parameters Are Required:

   The recursive state depends on:

   - Which array element we are processing.
   - What sum has been formed so far.

   The same index can be reached with
   different current sums.

   Therefore, the index alone is insufficient.

7. Memoization:

   dp[i][currentSum + offset] stores the
   number of valid expressions from state
   (i, currentSum).

   -1 = Not calculated
    0 = Calculated, but no valid expressions
    Positive value = Number of valid expressions

8. Why Offset Is Required:

   The current sum can be negative.

   A vector cannot be accessed using
   a negative index.

   Since the possible sums range from
   -totalSum to +totalSum, we use:

       offset = totalSum

       column = currentSum + offset

   This maps the possible sums to valid
   non-negative DP indices.

9. Overlapping Subproblems:

   Different sign assignments can reach
   the same index with the same currentSum.

   Example:

       +1 -1 = 0
       -1 +1 = 0

   Both expressions reach the same state
   after processing two elements.

   Their remaining subproblem is identical.

   Memoization avoids recalculating that state.

10. Downward Journey:

    Every recursive call processes one
    additional array element.

        solve(0, 0)
        solve(1, ...)
        solve(2, ...)
        ...

    The recursion stops when i == n.

11. Return Journey:

    The positive-sign branch returns
    its number of valid expressions.

    The negative-sign branch returns
    its number of valid expressions.

    Both results are added.

    The result is stored in dp[i][column].

12. Time Complexity:

    O(n * S)

    Where:
        n = Number of array elements
        S = Sum of all elements

    There are at most:

        n * (2 * S + 1)

    memoization states.

    Each state performs constant additional work.

13. Auxiliary Space:

    O(n * S) for the 2D memoization table.

    O(n) for the recursive call stack.

14. Total Auxiliary Space:

    O(n * S).

15. Important Observations:

    - This is a counting problem.
    - Every element has two sign choices.
    - Both recursive results are added.
    - The state requires two parameters.
    - The same index can have different current sums.
    - Negative sums require an offset for array indexing.
    - Different paths can reach the same state.
    - Memoization avoids repeated state calculations.
    - The target must be within [-S, +S].
    - An empty expression has sum zero.

16. Interview Follow-ups:

    - Why do we need a 2D DP table?
    - Why is the current sum part of the state?
    - Why do we add both recursive results?
    - Why is an offset required?
    - What happens when target > totalSum?
    - Explain overlapping subproblems.
    - Derive the state transition independently.
    - Convert memoization into tabulation.
    - Derive the equivalent subset-sum formulation.
*/