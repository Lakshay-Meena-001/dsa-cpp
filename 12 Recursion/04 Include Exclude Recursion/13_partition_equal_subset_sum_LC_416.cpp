/*
Question:
Determine whether an array can be divided into
two subsets having equal sums.

LeetCode 416: Partition Equal Subset Sum

Input:
nums = {1, 5, 11, 5}

Output:
true

Approach:
1. Calculate the total sum.
2. If total sum is odd, return false.
3. Calculate target = totalSum / 2.
4. Use Include/Exclude recursion to check
   whether a subset with this target exists.
5. Return the Boolean result.
*/

#include <iostream>
#include <vector>
using namespace std;

// Checks whether a subset with the target sum exists.
bool subsetSum(vector<int> &nums, int index, int remainingSum)
{
    // Base Case 1:
    // Required sum has been achieved.
    if (remainingSum == 0)
    {
        return true;
    }

    // Base Case 2:
    // All elements have been processed.
    if (index == nums.size())
    {
        return false;
    }

    // Include Choice:
    if (nums[index] <= remainingSum)
    {
        if (subsetSum(nums, index + 1, remainingSum - nums[index]))
        {
            return true;
        }
    }

    // Exclude Choice:
    return subsetSum(nums, index + 1, remainingSum);
}

// Checks whether equal partition is possible.
bool canPartition(vector<int> &nums)
{
    int totalSum = 0;

    // Calculate total sum.
    for (int element : nums)
    {
        totalSum += element;
    }

    // Equal partition is impossible for odd total sum.
    if (totalSum % 2 != 0)
    {
        return false;
    }

    // Each subset must have half of the total sum.
    int target = totalSum / 2;

    // Initial Recursive Call:
    return subsetSum(nums, 0, target);
}

int main()
{
    vector<int> nums = {1, 5, 11, 5};

    bool answer = canPartition(nums);

    if (answer)
    {
        cout << "Equal partition is possible." << endl;
    }
    else
    {
        cout << "Equal partition is not possible." << endl;
    }

    return 0;
}

/*
Pattern Used:
Mathematical Transformation
Include / Exclude Recursion
Boolean Recursion
Subset Sum
Early Termination

Dry Run:

Input:
{1, 5, 11, 5}

Total Sum:
1 + 5 + 11 + 5 = 22

Target:
22 / 2 = 11

Now check:
Does any subset have sum 11?

Valid selection:
{11}

Remaining elements:
{1, 5, 5}

Other partition:
{1, 5, 5}

Both subset sums are 11.

Downward Journey:

subsetSum(0, 11)

Include 1:
subsetSum(1, 10)

Include 5:
subsetSum(2, 5)

11 > 5:
Cannot include 11.

Explore Exclude:
subsetSum(3, 5)

Include 5:
subsetSum(4, 0)

Base Case:
remainingSum == 0

Return true.

Return Journey:

true propagates through recursive calls.

Once a valid subset is found,
remaining exploration is unnecessary.

Time Complexity:
O(2^N)

Every element has two choices in the worst case.

Auxiliary Space Complexity:
O(N)

Maximum recursion depth is N + 1.

Important Observations:

1. Equal partition requires both subsets to have equal sums.
2. Target = totalSum / 2.
3. Odd total sum means impossible partition.
4. Even total sum means subset sum can be checked.
5. Include and Exclude choices remain unchanged.
6. Boolean return type represents existence.
7. Early return avoids unnecessary exploration.
8. This implementation assumes positive integers.
9. Dynamic Programming can optimize this solution later.
*/