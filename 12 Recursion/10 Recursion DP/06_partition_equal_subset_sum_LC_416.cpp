/*
Question:
Given an integer array nums, determine whether
it can be partitioned into two subsets such that
the sum of both subsets is equal.

Every element must belong to exactly one subset.

Input:
nums = [1, 5, 11, 5]

Output:
true

Explanation:

Subset 1 = [1, 5, 5]
Subset 2 = [11]

Sum 1 = 11
Sum 2 = 11

Approach:
1. Calculate the total sum of the array.
2. If totalSum is odd, equal partition is impossible.
3. Otherwise, calculate target = totalSum / 2.
4. Use an index i to represent the current element.
5. Explore two choices:
   a. Include the current element.
   b. Exclude the current element.
6. Check whether either choice can form the target.
7. Store calculated states in a 2D memoization table.
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

class Solution
{
private:
    vector<vector<int>> dp;

    // Returns whether a subset starting from index i
    // can form the remaining target sum.
    bool solve(int i, int target, vector<int> &nums)
    {
        int n = nums.size();

        // Base Case:
        // Required target has been achieved.
        if (target == 0)
        {
            return true;
        }

        // Base Case:
        // All elements have been considered,
        // but the target has not been achieved.
        if (i == n)
        {
            return false;
        }

        // Base Case:
        // Remaining target cannot be negative
        // because all array elements are non-negative.
        if (target < 0)
        {
            return false;
        }

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[i][target] != -1)
        {
            return dp[i][target];
        }

        // Choice 1: Include the current element.
        //
        // Subtract nums[i] from the required target
        // and move to the next array element.
        bool include = false;

        if (nums[i] <= target)
        {
            include = solve(i + 1, target - nums[i], nums);
        }

        // Choice 2: Exclude the current element.
        //
        // Keep the target unchanged and move
        // to the next array element.
        bool exclude = solve(i + 1, target, nums);

        // Either choice can produce the required sum.
        bool answer = include || exclude;

        // Store the result of the current state.
        dp[i][target] = answer;

        return dp[i][target];
    }

public:
    bool canPartition(vector<int> &nums)
    {
        int n = nums.size();

        // Calculate the total sum of all elements.
        int totalSum = accumulate(nums.begin(), nums.end(), 0);

        // Equal partition is impossible if total sum is odd.
        if (totalSum % 2 != 0)
        {
            return false;
        }

        // Both subsets must have this sum.
        int target = totalSum / 2;

        // Initialize the 2D memoization table.
        // -1 means the state has not been calculated.
        //
        // Rows represent array indices.
        // Columns represent remaining target sums.
        dp.assign(n, vector<int>(target + 1, -1));

        return solve(0, target, nums);
    }
};

int main()
{
    Solution solution;

    vector<int> nums = {1, 5, 11, 5};

    bool result = solution.canPartition(nums);

    cout << "Input Array: ";

    for (int num : nums)
    {
        cout << num << " ";
    }

    cout << endl;

    cout << boolalpha;
    cout << "Can Partition: " << result << endl;

    return 0;
}

/*
THEORY: PARTITION EQUAL SUBSET SUM (LC 416)

1. Pattern:
   Include/Exclude Recursion +
   Subset Sum +
   Decision Problem +
   Overlapping Subproblems +
   2D Memoization (Top-Down Dynamic Programming).

2. Recursive State:

   solve(i, target)

   i = Current array index.
   target = Remaining sum required.

   Contract:
   Returns whether a subset formed using
   elements from index i onwards can produce
   the remaining target sum.

3. Mathematical Transformation:

   Let totalSum be the sum of all array elements.

   For equal partition:

       subset1 + subset2 = totalSum

       subset1 = subset2

   Therefore:

       subset1 = totalSum / 2

   The problem becomes:

       Does any subset have sum totalSum / 2?

4. Initial Validation:

   If totalSum is odd:

       Return false.

   An odd integer cannot be divided into
   two equal integer subset sums.

5. Base Cases:

   Case A:

       If target == 0:

           Return true.

       Required sum has been achieved.

   Case B:

       If i == n:

           Return false.

       All elements have been considered,
       but the required sum has not been achieved.

   Case C:

       If target < 0:

           Return false.

       This is invalid because the problem
       contains non-negative elements.

6. Recursive Choices:

   Choice A: Include Current Element.

       solve(i + 1, target - nums[i])

       Explanation:
       - Select the current element.
       - Subtract its value from the remaining target.
       - Move to the next index.

   Choice B: Exclude Current Element.

       solve(i + 1, target)

       Explanation:
       - Do not select the current element.
       - Keep the target unchanged.
       - Move to the next index.

7. Recursive Relation:

   solve(i, target) =

       include || exclude

   More explicitly:

       solve(i + 1, target - nums[i])
       ||
       solve(i + 1, target)

   The result is true if either choice
   can produce the required sum.

8. Memoization:

   dp[i][target] stores whether the remaining
   target can be formed using elements
   starting from index i.

   -1 = Not calculated
    0 = False
    1 = True

9. Why Two Parameters Are Required:

   The answer depends on:

   - Which array element is currently considered.
   - What remaining target sum is required.

   The same index can be reached with
   different remaining targets.

   Therefore, both values are required
   to identify a recursive state.

10. Overlapping Subproblems:

    Different include/exclude combinations
    can reach the same state (i, target).

    Memoization avoids recalculating
    previously visited states.

11. Downward Journey:

    Each recursive call processes the next
    array element:

        solve(0, target)
        solve(1, ...)
        solve(2, ...)
        ...

    Recursion stops when target becomes zero
    or all elements have been considered.

12. Return Journey:

    Include and exclude branches return
    boolean results.

    Logical OR combines both results.

    The result is stored in dp[i][target].

13. Time Complexity:

    O(n * target)

    There are at most:

        n * (target + 1)

    memoization states.

    Each state performs constant additional work.

14. Auxiliary Space:

    O(n * target) for the 2D memoization table.

    O(n) for the recursive call stack.

15. Total Auxiliary Space:

    O(n * target).

16. Important Observations:

    - This is a decision problem.
    - We only need to determine whether
      an equal partition is possible.
    - An odd total sum immediately gives false.
    - Equal partition becomes a subset-sum problem.
    - Every element has include and exclude choices.
    - An element is considered only once.
    - Both branches move to the next index.
    - The state requires two parameters.
    - Logical OR combines the two choices.
    - Non-negative input values allow target pruning.
    - Memoization prevents repeated state calculations.

17. Difference From Target Sum:

    Target Sum:
        Assign '+' or '-' to every element.
        Count the number of valid expressions.

    Partition Equal Subset Sum:
        Select or skip every element.
        Determine whether a subset with
        totalSum / 2 exists.

    Both use include/exclude recursion,
    but their objectives and state transitions differ.

18. Interview Follow-ups:

    - Why must the total sum be even?
    - How does equal partition become subset sum?
    - Why do we need both index and target?
    - Why do we use logical OR?
    - Why does include move to i + 1?
    - Why does exclude keep the target unchanged?
    - Explain overlapping subproblems.
    - Convert memoization into tabulation.
    - Can this problem be solved using
      a 1D DP array?
    - What changes if negative numbers are allowed?
*/