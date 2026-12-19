/*
Question:
The Fibonacci numbers are defined as follows:

F(0) = 0
F(1) = 1

F(n) = F(n - 1) + F(n - 2), for n > 1.

Given an integer n, return the nth Fibonacci number.

Input:
n = 5

Output:
5

Explanation:
F(0) = 0
F(1) = 1
F(2) = 1
F(3) = 2
F(4) = 3
F(5) = 5

Approach:
1. Use recursion to break the problem into
   two smaller subproblems.
2. Calculate fib(n - 1) and fib(n - 2).
3. Add both results to get fib(n).
4. Store calculated results in a 1D
   memoization array.
5. If a state has already been calculated,
   return its stored result.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    vector<int> dp;

    // Returns the nth Fibonacci number.
    int solve(int n)
    {
        // Base Case:
        // First Fibonacci number.
        if (n == 0)
        {
            return 0;
        }

        // Base Case:
        // Second Fibonacci number.
        if (n == 1)
        {
            return 1;
        }

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[n] != -1)
        {
            return dp[n];
        }

        // Recursive Call 1:
        // Calculate the previous Fibonacci number.
        int first = solve(n - 1);

        // Recursive Call 2:
        // Calculate the Fibonacci number before that.
        int second = solve(n - 2);

        // Combine both subproblem results.
        int answer = first + second;

        // Store the result of the current state.
        dp[n] = answer;

        return dp[n];
    }

public:
    int fib(int n)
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

    int n = 5;

    int result = solution.fib(n);

    cout << "Input: " << n << endl;
    cout << "Fibonacci Number: " << result << endl;

    return 0;
}

/*
THEORY: FIBONACCI NUMBER (LC 509)

1. Pattern:
   Linear Recursion + Overlapping Subproblems +
   Memoization (Top-Down Dynamic Programming).

2. Recursive State:

   solve(n)

   n = Current Fibonacci index.

   Contract:
   Returns the nth Fibonacci number.

3. Base Cases:

   solve(0) = 0
   solve(1) = 1

   These are the two initial Fibonacci values.

4. Recursive Relation:

   solve(n) = solve(n - 1) + solve(n - 2)

   Each state depends on the previous two states.

5. Recursive Choices:

   First Subproblem:
       solve(n - 1)

   Second Subproblem:
       solve(n - 2)

   Combine:
       solve(n - 1) + solve(n - 2)

6. Memoization:

   dp[n] stores the calculated Fibonacci
   number for state n.

   -1 = Not calculated
    0 = Valid Fibonacci result
    Positive value = Calculated result

7. Overlapping Subproblems:

   The naive recursive solution calculates
   the same Fibonacci states multiple times.

   Example:

       solve(5)
       /      \
   solve(4)  solve(3)

   solve(3) is also calculated inside solve(4).

   Memoization avoids recalculating these states.

8. Downward Journey:

   Recursion moves from a larger state
   towards smaller states:

       solve(n)
       solve(n - 1)
       solve(n - 2)
       ...

   Execution continues until a base case is reached.

9. Return Journey:

   The results of solve(n - 1) and solve(n - 2)
   are added.

   The calculated answer is stored in dp[n]
   before returning to the previous call.

10. Time Complexity:

    O(n)

    There are n + 1 possible states.
    Each state is calculated at most once.
    Each state performs constant additional work.

11. Auxiliary Space:

    O(n) for the memoization array.

    O(n) for the recursive call stack.

12. Total Auxiliary Space:

    O(n).

13. Important Observations:

    - Fibonacci follows a two-branch recurrence.
    - The same states are encountered repeatedly
      in naive recursion.
    - Memoization stores previously calculated results.
    - The state is represented using one parameter.
    - No substring or additional data structure
      is required apart from the DP array.
    - This is a classic example of overlapping
      subproblems.
    - Not every recursive problem requires DP.

14. Interview Follow-ups:

    - Write the naive recursive solution.
    - Explain why naive recursion is exponential.
    - Draw the recursion tree for n = 5.
    - Identify overlapping subproblems.
    - Explain memoization and cache hits.
    - Convert memoization into tabulation.
    - Explain the difference between top-down
      and bottom-up DP.
    - Can Fibonacci be solved using O(1)
      auxiliary space?
*/