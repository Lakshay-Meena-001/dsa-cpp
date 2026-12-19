/*
Question:
You are given an integer array coins representing
different coin denominations and an integer amount.

Return the fewest number of coins needed to make
up the given amount.

If the amount cannot be formed, return -1.

Each coin denomination can be used unlimited times.

Input:
coins = [1, 2, 5]
amount = 11

Output:
3

Explanation:
5 + 5 + 1 = 11

Minimum number of coins = 3

Approach:
1. Use the remaining amount as the recursive state.
2. Explore every available coin denomination.
3. Select a coin if its value does not exceed
   the remaining amount.
4. Subtract the selected coin from the amount.
5. Recursively solve the remaining amount.
6. Add 1 for the selected coin.
7. Return the minimum result among all choices.
8. Store calculated states in a 1D memoization array.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Solution
{
private:
    vector<int> dp;

    // Returns the minimum number of coins required
    // to make the remaining amount.
    int solve(int amount, vector<int> &coins)
    {
        // Base Case:
        // Amount zero means the target has been achieved.
        // No additional coins are required.
        if (amount == 0)
        {
            return 0;
        }

        // Base Case:
        // Negative amount is invalid.
        if (amount < 0)
        {
            return INT_MAX;
        }

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[amount] != -1)
        {
            return dp[amount];
        }

        // Initially, assume the current amount
        // cannot be formed.
        int minimumCoins = INT_MAX;

        // Explore every available coin denomination.
        for (int coin : coins)
        {
            // Select the coin only if it does not
            // exceed the remaining amount.
            if (coin <= amount)
            {
                // Recursively solve the remaining amount.
                int result = solve(amount - coin, coins);

                // Add one only if the remaining amount
                // can be formed successfully.
                if (result != INT_MAX)
                {
                    int currentCoins = 1 + result;

                    // Update the minimum number of coins.
                    minimumCoins = min(minimumCoins, currentCoins);
                }
            }
        }

        // Store the result of the current state.
        dp[amount] = minimumCoins;

        return dp[amount];
    }

public:
    int coinChange(vector<int> &coins, int amount)
    {
        // Initialize the memoization array.
        // -1 means the state has not been calculated.
        dp.assign(amount + 1, -1);

        int answer = solve(amount, coins);

        // If the target amount cannot be formed,
        // return -1 as required by the problem.
        if (answer == INT_MAX)
        {
            return -1;
        }

        return answer;
    }
};

int main()
{
    Solution solution;

    vector<int> coins = {1, 2, 5};
    int amount = 11;

    int result = solution.coinChange(coins, amount);

    cout << "Coin Denominations: ";

    for (int coin : coins)
    {
        cout << coin << " ";
    }

    cout << endl;

    cout << "Target Amount: " << amount << endl;

    cout << "Minimum Number of Coins: "
         << result << endl;

    return 0;
}

/*
THEORY: COIN CHANGE (LC 322)

1. Pattern:
   Choice-Based Recursion +
   Optimization Problem +
   Overlapping Subproblems +
   Memoization (Top-Down Dynamic Programming).

2. Recursive State:

   solve(amount)

   amount = Remaining amount to be formed.

   Contract:
   Returns the minimum number of coins required
   to form the remaining amount.

3. Base Cases:

   Case A:

       solve(0) = 0

       The target amount has been achieved.
       No additional coins are required.

   Case B:

       solve(amount) = INVALID, when amount < 0

       A negative remaining amount is invalid.

       In the implementation, INT_MAX represents
       an impossible state.

4. Recursive Choices:

   For every coin denomination:

       If coin <= amount:

           Select the coin.

           Remaining amount:
               amount - coin

           Recursive result:
               solve(amount - coin)

           Total coins:
               1 + solve(amount - coin)

5. Recursive Relation:

   solve(amount) = min(
       1 + solve(amount - coin)
   )

   The minimum is calculated over all valid
   coin denominations.

   Invalid recursive results are ignored.

6. Why Unlimited Coin Usage Works:

   After selecting a coin, the recursive call
   receives the same coins array.

   Therefore, the same denomination can be
   selected again in subsequent recursive calls.

   There is no index increment or coin removal.

7. Memoization:

   dp[amount] stores the minimum number of coins
   required to form the remaining amount.

   -1 = Not calculated
    0 = Valid result for amount zero
    Positive value = Minimum coins required
    INT_MAX = Amount cannot be formed

8. Overlapping Subproblems:

   Different coin-selection paths can reach
   the same remaining amount.

   Example:

       amount = 11

       Selecting coin 1:
           solve(10)

       Selecting coin 2:
           solve(9)

       Selecting coin 5:
           solve(6)

   Further recursive branches can reach
   previously visited amounts.

   Memoization prevents repeated calculations.

9. Downward Journey:

   Every valid recursive choice reduces
   the remaining amount:

       solve(amount)
       solve(amount - coin)
       ...

   The recursion eventually reaches amount = 0
   or an invalid negative amount.

10. Return Journey:

    Each recursive call returns the minimum
    number of coins needed for its remaining amount.

    One is added for the selected coin.

    The minimum result across all valid choices
    is stored in dp[amount].

11. Time Complexity:

    O(amount * k)

    Where:
        amount = Target amount
        k = Number of coin denominations

    There are amount + 1 possible states.

    Each state explores at most k denominations.

12. Auxiliary Space:

    O(amount) for the memoization array.

    O(amount) for the recursive call stack
    in the worst case when coin denomination 1
    is repeatedly selected.

13. Total Auxiliary Space:

    O(amount).

14. Important Observations:

    - This is a minimum optimization problem.
    - Every state explores all available denominations.
    - We use min(), not max() or addition
      of all recursive results.
    - One is added for every selected coin.
    - Unlimited coin usage is allowed.
    - The state is represented using remaining amount.
    - Different paths can reach the same amount.
    - Memoization avoids recalculating those states.
    - INT_MAX represents an impossible state.
    - We must avoid adding 1 to INT_MAX because
      that can cause integer overflow.

15. Interview Follow-ups:

    - Why do we use INT_MAX?
    - Why is amount zero a successful base case?
    - Why do we explore every coin denomination?
    - Why can the same coin be selected repeatedly?
    - Why do we use min()?
    - Identify overlapping subproblems.
    - Explain the recursive state contract.
    - Convert memoization into tabulation.
    - Is a greedy approach always correct?
    - Can this problem be solved using a 1D DP array?
*/