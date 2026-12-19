/*
Question:
Generate all unique subsets from an array containing duplicates.

LeetCode 90: Subsets II

Input:
nums = {1, 2, 2}

Output:
{}
{1}
{1, 2}
{1, 2, 2}
{2}
{2, 2}

Approach:
1. Sort the input array.
2. Start with an empty subset.
3. Use a loop to explore available elements.
4. Skip duplicates at the same recursion level.
5. Add the selected element to current.
6. Recursively explore the remaining elements.
7. Backtrack using pop_back().
8. Store every current subset in result.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Generates all unique subsets.
void generateSubsets(vector<int> &nums, int startIndex, vector<int> &current, vector<vector<int>> &result)
{
    // Store the current subset.
    result.push_back(current);

    // Explore available elements.
    for (int i = startIndex; i < nums.size(); i++)
    {
        // Skip duplicates at the same recursion level.
        if (i > startIndex && nums[i] == nums[i - 1])
        {
            continue;
        }

        // Include Choice:
        current.push_back(nums[i]);

        // Recursive Call:
        // Explore elements after the selected element.
        generateSubsets(nums, i + 1, current, result);

        // Backtracking:
        current.pop_back();
    }
}

int main()
{
    vector<int> nums = {1, 2, 2};

    vector<int> current;
    vector<vector<int>> result;

    // Sort the array to bring duplicates together.
    sort(nums.begin(), nums.end());

    // Initial Recursive Call:
    generateSubsets(nums, 0, current, result);

    cout << "All Unique Subsets:" << endl;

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
Backtracking
Loop-Based Recursion
Subset Generation
Duplicate Handling
Start Index as State

Dry Run:

Input:
{1, 2, 2}

Initial Call:
generateSubsets(0, {})

Downward Journey:

Level 0:
current = {}

Choose 1:
current = {1}

Level 1:
Choose first 2:
current = {1, 2}

Level 2:
Choose second 2:
current = {1, 2, 2}

Store:
{1, 2, 2}

Backtrack:
current = {1, 2}

Return to Level 1:
Skip duplicate 2 at this level.

Backtrack:
current = {1}

Return to Level 0:
Choose first 2:
current = {2}

Choose second 2:
current = {2, 2}

Store:
{2, 2}

Backtrack:
current = {2}

Skip duplicate 2 at Level 0.

Return Journey:

Each recursive call returns after exploring
all available choices from its startIndex.

Time Complexity:
O(N * 2^N)

There can be at most 2^N subsets.
Copying each subset can take O(N).

Auxiliary Space Complexity:
O(N)

Recursion depth and current subset require O(N).

Output Space Complexity:
O(N * 2^N) upper bound.

Important Observations:

1. Sorting places duplicate values together.
2. startIndex prevents reusing earlier positions.
3. The loop explores multiple available choices.
4. The condition i > startIndex identifies duplicates
   at the same recursion level.
5. We skip duplicates at the same level,
   not at every level.
6. Therefore {2, 2} remains a valid subset.
7. pop_back() restores the previous state.
8. This is loop-based backtracking,
   unlike the explicit two-call Include/Exclude version.
*/