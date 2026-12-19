/*
Question:
Generate all possible subsets of an array using recursion.
LeetCode 78: Subsets

Input:
nums = {1, 2, 3}

Output:
{}
{1}
{2}
{3}
{1, 2}
{1, 3}
{2, 3}
{1, 2, 3}

Approach:
1. Start from index 0 with an empty subset.
2. At every index, make two choices:
   Include or Exclude the current element.
3. Recursively process the next index.
4. When all elements are processed, store the subset.
*/

#include <iostream>
#include <vector>
using namespace std;

// Generates all possible subsets.
void generateSubsets(vector<int> &nums, int index, vector<int> &current, vector<vector<int>> &result)
{
    // Base Case:
    // All elements have been considered.
    if (index == nums.size())
    {
        result.push_back(current);
        return;
    }

    // Include Choice:
    current.push_back(nums[index]);

    // Recursive Call:
    generateSubsets(nums, index + 1, current, result);

    // Backtracking:
    current.pop_back();

    // Exclude Choice:
    generateSubsets(nums, index + 1, current, result);
}

int main()
{
    vector<int> nums = {1, 2, 3};

    vector<int> current;
    vector<vector<int>> result;

    // Initial Recursive Call:
    generateSubsets(nums, 0, current, result);

    cout << "All Subsets:" << endl;

    for (const vector<int> &subset : result)
    {
        cout << "{ ";

        for (int element : subset)
        {
            cout << element << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}

/*
Pattern Used:
Include / Exclude Recursion
Decision Tree
Index as State
Backtracking
Power Set Generation

Dry Run:

Input:
{1, 2, 3}

Initial Call:
generateSubsets(0, {})

Downward Journey:

                         {}
                    /         \
              Include 1     Exclude 1
                 {1}            {}
               /    \          /    \
          Include 2 Exclude 2 Include 2 Exclude 2
            {1,2}    {1}       {2}       {}
              ...     ...       ...      ...

Include-first traversal generates:

{1, 2, 3}
{1, 2}
{1, 3}
{1}
{2, 3}
{2}
{3}
{}

Return Journey:

1. Each recursive call explores both choices.
2. After the Include branch returns, pop_back()
   restores the previous subset.
3. The Exclude branch is explored.
4. The function returns after both branches finish.

Time Complexity:
O(N * 2^N)

There are 2^N subsets.
Copying each subset into result takes up to O(N).

Auxiliary Space Complexity:
O(N)

Recursion depth and current subset require O(N).

Output Space Complexity:
O(N * 2^N)

Important Observations:

1. A subset can contain any selection of input elements.
2. Empty subset is valid.
3. Original array order is preserved by this implementation.
4. Every element has Include and Exclude choices.
5. Total subsets for N distinct elements = 2^N.
6. LeetCode 78 assumes distinct input elements.
7. Duplicate handling is a separate problem:
   LeetCode 90 — Subsets II.
8. Subsequence and subset have different definitions,
   even though this implementation generates both
   using the same Include/Exclude structure.
*/