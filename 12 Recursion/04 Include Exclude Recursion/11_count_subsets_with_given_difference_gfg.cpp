/*
Question:
Count the number of ways to divide an array into two subsets
such that the difference between their sums equals D.

GFG: Count Subsets with Given Difference

Input:
arr = {1, 1, 2, 3}
D = 1

Output:
3

Approach:
1. Calculate the total sum of the array.
2. Calculate target = (totalSum + D) / 2.
3. If totalSum + D is odd, return 0.
4. Count subsets whose sum equals target.
5. Use Include/Exclude recursion for counting.
*/

#include <iostream>
#include <vector>
using namespace std;

// Counts subsets having the required sum.
int countSubsets(vector<int> &arr, int index, int remainingSum)
{
    // Base Case 1:
    // A valid subset has been found.
    if (index == arr.size())
    {
        return remainingSum == 0 ? 1 : 0;
    }

    // Include Choice:
    int include = 0;

    if (arr[index] <= remainingSum)
    {
        include = countSubsets(arr, index + 1, remainingSum - arr[index]);
    }

    // Exclude Choice:
    int exclude = countSubsets(arr, index + 1, remainingSum);

    // Combine both choices.
    return include + exclude;
}

// Counts partitions having the given difference.
int countPartitions(vector<int> &arr, int D)
{
    int totalSum = 0;

    // Calculate total array sum.
    for (int element : arr)
    {
        totalSum += element;
    }

    // Calculate the transformed target.
    int requiredSum = totalSum + D;

    // Base Condition 1:
    // The target must be nonnegative.
    if (requiredSum < 0)
    {
        return 0;
    }

    // Base Condition 2:
    // Target must be an integer.
    if (requiredSum % 2 != 0)
    {
        return 0;
    }

    int target = requiredSum / 2;

    // Initial Recursive Call:
    return countSubsets(arr, 0, target);
}

int main()
{
    vector<int> arr = {1, 1, 2, 3};
    int D = 1;

    int answer = countPartitions(arr, D);

    cout << "Number of partitions = " << answer << endl;

    return 0;
}

/*
Pattern Used:
Mathematical Transformation
Include / Exclude Recursion
Counting Recursion
Index as State
Remaining Sum as State

Dry Run:

Array:
{1, 1, 2, 3}

D = 1

Total Sum:
1 + 1 + 2 + 3 = 7

Required Subset Sum:

target = (7 + 1) / 2
target = 4

Now count subsets having sum 4.

Valid subsets:

1. {1, 3} using first 1
2. {1, 3} using second 1
3. {1, 1, 2}

Total = 3.

Downward Journey:

countSubsets(0, 4)

Every element has two choices:
    Include
    Exclude

Include:
    Subtract current element from remainingSum.

Exclude:
    Keep remainingSum unchanged.

Base Case:

When all elements are processed:
    If remainingSum == 0, return 1.
    Otherwise, return 0.

Return Journey:

include = count from Include branch.
exclude = count from Exclude branch.

Return:
include + exclude.

Time Complexity:
O(2^N)

Every element has two choices.

Auxiliary Space Complexity:
O(N)

Maximum recursion depth is N + 1.

Important Observations:

1. Partition problem is transformed into subset sum.
2. TotalSum + D must be nonnegative.
3. TotalSum + D must be even.
4. Target = (TotalSum + D) / 2.
5. After transformation, use counting recursion.
6. Include and Exclude counts are added.
7. This implementation assumes nonnegative array elements.
8. For large counts, integer overflow is possible.
9. DP can optimize repeated states later.
*/