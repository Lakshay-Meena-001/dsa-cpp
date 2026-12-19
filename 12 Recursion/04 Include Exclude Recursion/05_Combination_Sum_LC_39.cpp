/*
Question:
Find all unique combinations whose sum equals the target.
An element can be chosen unlimited times.

LeetCode 39: Combination Sum

Input:
candidates = {2, 3, 6, 7}
target = 7

Output:
{2, 2, 3}
{7}

Approach:
1. Start with an empty combination.
2. Explore available candidates using a loop.
3. Choose a candidate if it does not exceed the remaining target.
4. Recursively explore from the same index because reuse is allowed.
5. Backtrack using pop_back().
6. When remaining target becomes zero, store the combination.
*/

#include <iostream>
#include <vector>
using namespace std;

// Generates combinations whose sum equals the target.
void combinationSum(vector<int> &candidates, int startIndex, int remainingTarget, vector<int> &current, vector<vector<int>> &result)
{
    // Base Case:
    // A valid combination has been found.
    if (remainingTarget == 0)
    {
        result.push_back(current);
        return;
    }

    // Explore available candidates.
    for (int i = startIndex; i < candidates.size(); i++)
    {
        // Pruning:
        // Skip candidates that exceed the remaining target.
        if (candidates[i] > remainingTarget)
        {
            continue;
        }

        // Include Choice:
        current.push_back(candidates[i]);

        // Recursive Call:
        // Use i instead of i + 1 because reuse is allowed.
        combinationSum(candidates, i, remainingTarget - candidates[i], current, result);

        // Backtracking:
        current.pop_back();
    }
}

/* 
// without using loop
void solve(
    vector<int> &arr,
    int index,
    int remainingTarget,
    vector<int> &current,
    vector<vector<int>> &result
)
{
    if (remainingTarget == 0)
    {
        result.push_back(current);
        return;
    }

    if (index == arr.size() || remainingTarget < 0)
    {
        return;
    }

    // Include current element.
    current.push_back(arr[index]);

    // Same index because reuse is allowed.
    solve(arr, index, remainingTarget - arr[index],
          current, result);

    current.pop_back();

    // Exclude current element.
    solve(arr, index + 1, remainingTarget,
          current, result);
}
*/

int main()
{
    vector<int> candidates = {2, 3, 6, 7};
    int target = 7;

    vector<int> current;
    vector<vector<int>> result;

    // Initial Recursive Call:
    combinationSum(candidates, 0, target, current, result);

    cout << "Valid Combinations:" << endl;

    for (const vector<int> &combination : result)
    {
        cout << "{ ";

        for (int element : combination)
        {
            cout << element << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}

/*
Pattern Used:
Loop-Based Recursion
Backtracking
Combination Generation
Remaining Target as State
Unlimited Element Reuse
Pruning

Dry Run:

Candidates:
{2, 3, 6, 7}

Target:
7

Initial Call:
combinationSum(0, 7, {})

Downward Journey:

Choose 2:
current = {2}
remainingTarget = 5

Choose 2 again:
current = {2, 2}
remainingTarget = 3

Choose 2 again:
2 > 3 is false.
remainingTarget becomes 1.

No candidate can complete the target.
Backtrack.

Choose 3:
current = {2, 2, 3}
remainingTarget = 0

Base Case:
Store {2, 2, 3}.

Return and backtrack.

Explore other choices:
Choose 3 from the root:
remainingTarget = 4

Choose 3 again:
remainingTarget = 1

No valid completion.

Choose 6:
remainingTarget = 1

No valid completion.

Choose 7:
current = {7}
remainingTarget = 0

Base Case:
Store {7}.

Return Journey:

Each recursive call returns after exploring
all candidates available from its startIndex.

After each recursive call, pop_back()
restores the previous combination.

Time Complexity:
Exponential.

The number of possible combinations can grow
exponentially with the target and candidate values.
Let T be the target and M the smallest candidate.
The recursion depth is at most T / M.

Auxiliary Space Complexity:
O(T / M)

This includes the recursion stack and current combination,
excluding the output storage.

Output Space Complexity:
Depends on the number and size of valid combinations.

Important Observations:

1. Loop explores available candidates.
2. startIndex prevents generating permutations
   of the same combination.
3. Recursive call uses i because reuse is allowed.
4. remainingTarget tracks the sum still required.
5. remainingTarget == 0 means a valid combination.
6. pop_back() restores the previous state.
7. All candidates are positive, so exceeding the
   remaining target cannot lead to a valid solution.
8. The input candidates are distinct as per LC 39.
*/