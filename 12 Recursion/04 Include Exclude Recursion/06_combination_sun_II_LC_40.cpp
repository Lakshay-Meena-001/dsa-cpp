/*
Question:
Generate all unique combinations whose sum equals target.
Each element can be used at most once.

LeetCode 40: Combination Sum II

Input:
candidates = {10, 1, 2, 7, 6, 1, 5}
target = 8

Output:
{1, 1, 6}
{1, 2, 5}
{1, 7}
{2, 6}

Approach:
1. Sort the input array.
2. Start with an empty combination.
3. Explore candidates using a loop.
4. Skip duplicates at the same recursion level.
5. Include the current candidate.
6. Recursively process the next index.
7. Backtrack using pop_back().
8. Store combinations when remainingTarget becomes zero.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Generates all unique combinations.
void combinationSum2(vector<int> &candidates, int startIndex, int remainingTarget, vector<int> &current, vector<vector<int>> &result)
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
        // Skip duplicate elements at the same recursion level.
        if (i > startIndex &&
            candidates[i] == candidates[i - 1])
        {
            continue;
        }

        // Pruning:
        // Sorted candidates cannot produce a valid answer
        // once the current candidate exceeds the remaining target.
        if (candidates[i] > remainingTarget)
        {
            break;
        }

        // Include Choice:
        current.push_back(candidates[i]);

        // Recursive Call:
        // Use i + 1 because every element can be used only once.
        combinationSum2(candidates, i + 1, remainingTarget - candidates[i], current, result);

        // Backtracking:
        current.pop_back();
    }
}

int main()
{
    vector<int> candidates = {10, 1, 2, 7, 6, 1, 5};
    int target = 8;

    vector<int> current;
    vector<vector<int>> result;

    // Sort candidates for duplicate handling and pruning.
    sort(candidates.begin(), candidates.end());

    // Initial Recursive Call:
    combinationSum2(candidates, 0, target, current, result);

    cout << "Unique Combinations:" << endl;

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
Loop-Based Backtracking
Combination Generation
Duplicate Handling
Start Index as State
Remaining Target as State
Pruning

Dry Run:

Sorted Input:
{1, 1, 2, 5, 6, 7, 10}

Target:
8

Initial Call:
combinationSum2(0, 8, {})

Downward Journey:

Choose first 1:
current = {1}
remainingTarget = 7

Choose second 1:
current = {1, 1}
remainingTarget = 6

Choose 6:
current = {1, 1, 6}
remainingTarget = 0

Base Case:
Store {1, 1, 6}.

Backtrack and explore other choices.

Choose first 1:
Choose 2:
current = {1, 2}
remainingTarget = 5

Choose 5:
current = {1, 2, 5}
remainingTarget = 0

Store {1, 2, 5}.

Other valid combination:
{1, 7}

Another valid combination:
{2, 6}

Return Journey:

After each recursive call:
1. Remove the selected element.
2. Restore the previous combination.
3. Continue exploring the remaining candidates.

Time Complexity:
O(2^N) search-tree nodes in the worst case,
with additional copying cost for storing results.
A conservative output-inclusive bound is O(N * 2^N).

Auxiliary Space Complexity:
O(N)

Recursion depth and current combination require O(N).

Output Space Complexity:
O(N * 2^N) upper bound.

Important Observations:

1. Sorting groups duplicate values together.
2. i > startIndex skips duplicates at the same level.
3. i + 1 prevents reusing an element.
4. remainingTarget tracks the sum still required.
5. remainingTarget == 0 identifies a valid combination.
6. break is valid because the array is sorted and
   all candidates are positive.
7. pop_back() restores the previous state.
8. Different positions containing the same value can
   both be selected in one combination.
9. Duplicate skipping must happen at the same level,
   not globally.
*/