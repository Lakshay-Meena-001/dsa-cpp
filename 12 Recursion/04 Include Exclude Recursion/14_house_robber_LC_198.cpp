/*
Question:
Find the maximum money that can be robbed
without robbing two adjacent houses.

LeetCode 198: House Robber

Input:
nums = {2, 7, 9, 3, 1}

Output:
12

Approach:
1. Start from house index 0.
2. If all houses are processed, return 0.
3. Rob current house and move two positions ahead.
4. Skip current house and move one position ahead.
5. Return the maximum of both choices.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Returns the maximum money that can be robbed.
int robHouse(vector<int> &nums, int index)
{
    // Base Case:
    // All houses have been processed.
    if (index >= nums.size())
    {
        return 0;
    }

    // Include Choice:
    // Rob the current house and skip the next house.
    int rob = nums[index] + robHouse(nums, index + 2);

    // Exclude Choice:
    // Skip the current house and move to the next house.
    int skip = robHouse(nums, index + 1);

    // Return the maximum amount.
    return max(rob, skip);
}

int main()
{
    vector<int> nums = {2, 7, 9, 3, 1};

    // Initial Recursive Call:
    int answer = robHouse(nums, 0);

    cout << "Maximum money = " << answer << endl;

    return 0;
}

/*
Pattern Used:
Include / Exclude Recursion
Optimization Recursion
Maximum Value Selection
Index as State
Recursive Decision Making

Dry Run:

Array:
{2, 7, 9, 3, 1}

Initial Call:
robHouse(0)

Downward Journey:

At index 0:
House value = 2

Rob:
2 + robHouse(2)

Skip:
robHouse(1)

At index 2:
House value = 9

Rob:
9 + robHouse(4)

Skip:
robHouse(3)

At index 4:
House value = 1

Rob:
1 + robHouse(6) = 1

Skip:
robHouse(5) = 0

Therefore:
robHouse(4) = max(1, 0) = 1

Return Journey:

robHouse(2) compares:
Rob = 9 + 1 = 10
Skip = robHouse(3) = 3

robHouse(2) = 10

At index 0:
Rob = 2 + 10 = 12
Skip = robHouse(1) = 11

Final Answer:
max(12, 11) = 12

Time Complexity:
O(2^N)

Each state can generate two recursive calls.
In the worst case, the recursion tree is exponential.

Auxiliary Space Complexity:
O(N)

Maximum recursion depth is O(N).

Important Observations:

1. Every house has two choices: Rob or Skip.
2. Robbing current house moves index by 2.
3. Skipping current house moves index by 1.
4. Both choices return possible maximum amounts.
5. max() selects the better result.
6. This is an optimization recursion problem.
7. The same index states are recalculated repeatedly.
8. Memoization can eliminate repeated calculations.
9. Full DP will be studied in the DP phase.
10. The solution also handles an empty array.
*/