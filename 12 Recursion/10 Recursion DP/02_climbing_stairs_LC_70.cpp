/*
Question:
You are climbing a staircase with n steps.

Each time, you can either climb:
1. One step.
2. Two steps.

Return the number of distinct ways to reach the top.

Input:
n = 3

Output:
3

Explanation:
The three possible ways are:

1 + 1 + 1
1 + 2
2 + 1

Approach:
1. Use recursion to calculate the number of ways
   to reach the remaining steps.
2. At every state, explore two choices:
   a. Climb one step.
   b. Climb two steps.
3. Add the results of both recursive calls.
4. Store calculated states in a 1D
   memoization array.
5. Return the stored result if a state
   has already been calculated.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    vector<int> dp;

    // Returns the number of ways to climb
    // the remaining n steps.
    int solve(int n)
    {
        // Base Case:
        // Exactly zero steps remaining means
        // we have successfully reached the top.
        //
        // There is one valid way to complete
        // this journey: do nothing more.
        if (n == 0)
        {
            return 1;
        }

        // Base Case:
        // Negative remaining steps are invalid.
        if (n < 0)
        {
            return 0;
        }

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[n] != -1)
        {
            return dp[n];
        }

        // Choice 1:
        // Climb one step.
        int oneStep = solve(n - 1);

        // Choice 2:
        // Climb two steps.
        int twoSteps = solve(n - 2);

        // Total ways:
        // Add the results of both choices.
        int answer = oneStep + twoSteps;

        // Store the result of the current state.
        dp[n] = answer;

        return dp[n];
    }

public:
    int climbStairs(int n)
    {
        // Initialize the memoization array.
        // -1 means the state has not been calculated.
        dp.assign(n + 1, -1);

        return solve(n);
    }
};

int main()
{
    Solution solution;

    int n = 3;

    int result = solution.climbStairs(n);

    cout << "Number of Stairs: " << n << endl;
    cout << "Total Ways: " << result << endl;

    return 0;
}

/*
THEORY: CLIMBING STAIRS (LC 70)

1. Pattern:
   Linear Recursion + Include/Choice-Based
   Recursion + Overlapping Subproblems +
   Memoization (Top-Down DP).

2. Recursive State:

   solve(n)

   n = Number of remaining steps.

   Contract:
   Returns the total number of distinct ways
   to reach the top from the current position
   when n steps are remaining.

3. Base Cases:

   Case A:
       solve(0) = 1

       Exactly zero steps remaining means
       the destination has been reached.

       There is one valid completion.

   Case B:
       solve(n) = 0, when n < 0

       Negative remaining steps mean that
       the current path has crossed the destination.

       Such a path is invalid.

4. Recursive Choices:

   Choice 1:
       Climb one step.

       solve(n - 1)

   Choice 2:
       Climb two steps.

       solve(n - 2)

5. Recursive Relation:

   solve(n) = solve(n - 1) + solve(n - 2)

   Both choices are independent possibilities.
   Therefore, their number of ways is added.

6. Memoization:

   dp[n] stores the total number of ways
   to climb n remaining steps.

   -1 = Not calculated
    0 = Valid calculated result
    Positive value = Calculated result

7. Overlapping Subproblems:

   Consider solve(4):

       solve(4)
       /      \
   solve(3)  solve(2)
    /   \      /   \
 solve(2) solve(1) ...

   solve(2) is reached through multiple paths.

   Without memoization, the same state is
   calculated repeatedly.

   Memoization calculates each state once.

8. Downward Journey:

   Recursion moves from larger remaining-step
   states towards smaller states.

       solve(n)
       solve(n - 1)
       solve(n - 2)
       ...

   The recursion stops when n becomes
   zero or negative.

9. Return Journey:

   The results of both choices are added:

       oneStep + twoSteps

   The result is stored in dp[n] and returned
   to the previous recursive call.

10. Time Complexity:

    O(n)

    There are n + 1 valid memoization states.

    Each state is calculated at most once.
    Each state performs constant additional work.

11. Auxiliary Space:

    O(n) for the memoization array.

    O(n) for the recursive call stack.

12. Total Auxiliary Space:

    O(n).

13. Important Observations:

    - This is a counting problem.
    - Each step offers two possible choices.
    - Both choices contribute to the total answer.
    - The state is represented using one parameter.
    - solve(0) must return 1, not 0.
    - Negative remaining steps represent invalid paths.
    - The recurrence is identical to Fibonacci.

14. Fibonacci Connection:

    Fibonacci:

        F(0) = 0
        F(1) = 1

        F(n) = F(n - 1) + F(n - 2)

    Climbing Stairs:

        ways(0) = 1
        ways(1) = 1

        ways(n) = ways(n - 1) + ways(n - 2)

    Therefore:

        ways(n) = F(n + 1)

    Climbing Stairs follows the Fibonacci
    sequence shifted by one position.

15. Interview Follow-ups:

    - Why does solve(0) return 1?
    - Why do we need the negative-step base case?
    - Why are the two recursive results added?
    - Identify the overlapping subproblems.
    - Explain why naive recursion is exponential.
    - Convert memoization into tabulation.
    - Can this problem be solved using O(1)
      auxiliary space?
    - Explain the Fibonacci connection.
*/