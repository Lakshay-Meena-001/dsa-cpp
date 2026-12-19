/*
Question:
You are a professional robber planning to rob houses
along a street.

Each house contains a certain amount of money.

You cannot rob two adjacent houses because doing so
will trigger the security alarm.

Given an integer array nums, return the maximum
amount of money you can rob.

Input:
nums = [2, 7, 9, 3, 1]

Output:
12

Explanation:
Rob house 0, house 2 and house 4.

2 + 9 + 1 = 12

Approach:
1. Use an index i to represent the current house.
2. At every house, explore two choices:
   a. Include the current house.
   b. Exclude the current house.
3. If we include the current house, skip the next
   adjacent house.
4. If we exclude the current house, move to the
   next house.
5. Return the maximum result of both choices.
6. Store calculated states in a 1D memoization array.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution
{
private:
    vector<int> dp;

    // Returns the maximum money that can be robbed
    // from house index i to the last house.
    int solve(int i, vector<int> &nums)
    {
        int n = nums.size();

        // Base Case:
        // If all houses have been considered,
        // no more money can be robbed.
        if (i >= n)
        {
            return 0;
        }

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[i] != -1)
        {
            return dp[i];
        }

        // Choice 1: Include the current house.
        //
        // Rob the current house and move to i + 2
        // because adjacent houses cannot be robbed.
        int include = nums[i] + solve(i + 2, nums);

        // Choice 2: Exclude the current house.
        //
        // Skip the current house and move to i + 1.
        int exclude = solve(i + 1, nums);

        // Choose the option that gives maximum money.
        int answer = max(include, exclude);

        // Store the result of the current state.
        dp[i] = answer;

        return dp[i];
    }

public:
    int rob(vector<int> &nums)
    {
        int n = nums.size();

        // Initialize the memoization array.
        // -1 means the state has not been calculated.
        dp.assign(n, -1);

        return solve(0, nums);
    }
};

int main()
{
    Solution solution;

    vector<int> nums = {2, 7, 9, 3, 1};

    int result = solution.rob(nums);

    cout << "House Money: ";

    for (int money : nums)
    {
        cout << money << " ";
    }

    cout << endl;

    cout << "Maximum Robbed Amount: "
         << result << endl;

    return 0;
}

/*
THEORY: HOUSE ROBBER (LC 198)

1. Pattern:
   Include/Exclude Recursion +
   Optimization Problem +
   Overlapping Subproblems +
   Memoization (Top-Down Dynamic Programming).

2. Recursive State:

   solve(i)

   i = Current house index.

   Contract:
   Returns the maximum amount of money that
   can be robbed from index i to the last house
   without robbing two adjacent houses.

3. Base Case:

   If i >= n:

       solve(i) = 0

   All houses have been considered.
   No additional money can be collected.

4. Recursive Choices:

   Choice A: Include Current House.

       include = nums[i] + solve(i + 2)

   Explanation:
   - Rob the current house.
   - Collect nums[i].
   - Skip the next adjacent house.
   - Continue from index i + 2.

   Choice B: Exclude Current House.

       exclude = solve(i + 1)

   Explanation:
   - Do not rob the current house.
   - Move to the next house.
   - Continue from index i + 1.

5. Recursive Relation:

   solve(i) = max(include, exclude)

   Therefore:

   solve(i) = max(
       nums[i] + solve(i + 2),
       solve(i + 1)
   )

   We maximize the collected money.

6. Memoization:

   dp[i] stores the maximum money that
   can be robbed from index i onwards.

   -1 = Not calculated
    0 = Valid calculated result
    Positive value = Calculated result

7. Overlapping Subproblems:

   Consider the recursive calls:

       solve(i)
       /      \
   solve(i+2) solve(i+1)

   These calls can eventually reach the
   same index through different paths.

   Without memoization, repeated states
   are calculated multiple times.

   Memoization avoids recalculating them.

8. Downward Journey:

   The recursive calls move towards
   larger indices:

       solve(0)
       solve(1)
       solve(2)
       ...

   The process stops when i >= n.

9. Return Journey:

   Both choices return their maximum
   possible future money.

   The current state compares:

       include
       exclude

   The maximum result is stored in dp[i]
   and returned to the previous call.

10. Time Complexity:

    O(n)

    There are n possible states.

    Each state is calculated at most once.
    Each state performs constant additional work.

11. Auxiliary Space:

    O(n) for the memoization array.

    O(n) for the recursive call stack.

12. Total Auxiliary Space:

    O(n).

13. Important Observations:

    - This is an optimization problem.
    - We need to maximize the collected money.
    - Include/Exclude is the central decision pattern.
    - Including the current house forces us
      to skip the next adjacent house.
    - Excluding the current house allows us
      to consider the next house.
    - The state is represented using one index.
    - Both choices are compared using max().
    - Unlike Climbing Stairs, we do not add
      the two recursive results.
    - Negative house values are not part of
      the standard problem constraints.
    - An empty selection is allowed.

14. Difference From Previous Problems:

    Fibonacci:
        Add two subproblem results.

    Climbing Stairs:
        Add the number of ways from two choices.

    House Robber:
        Take the maximum result from two choices.

    The recurrence depends on what the problem
    asks us to calculate.

15. Interview Follow-ups:

    - Why does the include choice move to i + 2?
    - Why does the exclude choice move to i + 1?
    - Why do we use max() instead of addition?
    - Identify overlapping subproblems.
    - Explain the recursive state contract.
    - What happens when nums contains only one house?
    - Convert memoization into tabulation.
    - Can this problem be solved using O(1)
      auxiliary space?
*/