/*
Question:
Count the number of ways to assign + and - signs
to array elements so that the expression equals target.

LeetCode 494: Target Sum

Input:
nums = {1, 1, 1, 1, 1}
target = 3

Output:
5

Approach:
1. Start from index 0 with the given target.
2. Assign + sign to the current element.
3. Assign - sign to the current element.
4. Recursively process the next element.
5. When all elements are processed, check whether
   the remaining target is zero.
6. Add the counts from both choices.
*/

#include <iostream>
#include <vector>
using namespace std;

// Counts valid sign assignments.
int findTargetSumWays(vector<int> &nums, int index, int remainingTarget)
{
    // Base Case:
    // All elements have been assigned signs.
    if (index == nums.size())
    {
        return remainingTarget == 0 ? 1 : 0;
    }

    // Choice 1:
    // Assign positive sign.
    int positive = findTargetSumWays(nums, index + 1, remainingTarget - nums[index]);

    // Choice 2:
    // Assign negative sign.
    int negative = findTargetSumWays(nums, index + 1, remainingTarget + nums[index]);

    // Count both choices.
    return positive + negative;
}

int main()
{
    vector<int> nums = {1, 1, 1, 1, 1};
    int target = 3;

    // Initial Recursive Call:
    int answer = findTargetSumWays(nums, 0, target);

    cout << "Number of ways = " << answer << endl;

    return 0;
}

/*
Pattern Used:
Two-Choice Recursion
Sign Assignment
Counting Recursion
Index as State
Remaining Target as State

Dry Run:

Input:
{1, 1, 1, 1, 1}

Target:
3

At every index:

Positive Choice:
remainingTarget - nums[index]

Negative Choice:
remainingTarget + nums[index]

Example valid assignment:

+1 +1 +1 +1 -1 = 3

Another valid assignment:

+1 +1 +1 -1 +1 = 3

There are five valid assignments in total.

Downward Journey:

findTargetSumWays(0, 3)

    Positive:
    findTargetSumWays(1, 2)

        Positive:
        findTargetSumWays(2, 1)

            Continue assigning + and - signs.

    Negative:
    findTargetSumWays(1, 4)

        Continue assigning + and - signs.

Every element receives exactly one sign.

Base Case:

When index == nums.size():

    remainingTarget == 0 -> Return 1
    Otherwise -> Return 0

Return Journey:

positive = number of valid assignments
           after assigning positive sign.

negative = number of valid assignments
           after assigning negative sign.

Return:
positive + negative.

Time Complexity:
O(2^N)

Every element has two sign choices.

Auxiliary Space Complexity:
O(N)

Maximum recursion depth is N + 1.

Important Observations:

1. Every element must receive exactly one sign.
2. Positive and negative are two recursive choices.
3. Index moves forward after every decision.
4. remainingTarget tracks the required difference.
5. Base case checks whether the final expression
   equals the original target.
6. Both branch counts are added.
7. Zero-valued elements still create two distinct
   sign assignments, even though the numerical result
   is unchanged.
8. The recursive solution is exponential.
9. Memoization and DP can optimize repeated states later.
*/