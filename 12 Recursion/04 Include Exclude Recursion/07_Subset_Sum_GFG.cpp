/*
Question:
Check whether a subset with the given target sum exists.

Input:
arr = {2, 3, 7, 8, 10}
target = 11

Output:
true

Approach:
1. Start from index 0 with target as remainingSum.
2. If remainingSum becomes zero, return true.
3. If all elements are processed, return false.
4. Include the current element if possible.
5. Exclude the current element.
6. Return true if either choice finds a valid subset.
*/

#include <iostream>
#include <vector>
using namespace std;

// Checks whether a subset with target sum exists.
bool subsetSum(
    vector<int> &arr,
    int index,
    int remainingSum)
{
    // Base Case 1:
    // Target sum has been achieved.
    if (remainingSum == 0)
    {
        return true;
    }

    // Base Case 2:
    // All elements have been processed.
    if (index == arr.size())
    {
        return false;
    }

    // Include Choice:
    // Include the current element if it does not exceed
    // the remaining sum.
    if (arr[index] <= remainingSum)
    {
        if (subsetSum(
                arr,
                index + 1,
                remainingSum - arr[index]))
        {
            return true;
        }
    }

    // Exclude Choice:
    return subsetSum(arr, index + 1, remainingSum);
}

int main()
{
    vector<int> arr = {2, 3, 7, 8, 10};
    int target = 11;

    bool answer = subsetSum(arr, 0, target);

    if (answer)
    {
        cout << "Subset with target sum exists." << endl;
    }
    else
    {
        cout << "Subset with target sum does not exist." << endl;
    }

    return 0;
}

/*
Pattern Used:
Include / Exclude Recursion
Boolean Recursion
Index as State
Early Termination

Dry Run:

Array:
{2, 3, 7, 8, 10}

Target:
11

Initial Call:
subsetSum(0, 11)

Downward Journey:

Include 2:
subsetSum(1, 9)

Include 3:
subsetSum(2, 6)

Include 7:
Cannot include because 7 > 6.

Exclude 7:
subsetSum(3, 6)

Include 8:
Cannot include because 8 > 6.

Exclude 8:
subsetSum(4, 6)

Include 10:
Cannot include because 10 > 6.

Exclude 10:
subsetSum(5, 6)

Base Case:
All elements processed.
Return false.

Backtrack and explore other choices.

At index 1, remainingSum = 9:
Exclude 3.

At index 2, remainingSum = 9:
Include 7.
remainingSum = 2.

Explore remaining choices.
No valid subset found on this branch.

Eventually:

Exclude 2:
subsetSum(1, 11)

Include 3:
subsetSum(2, 8)

Include 7:
subsetSum(3, 1)

7 cannot be included in remaining sum 1.
Explore Exclude choices.

Eventually the branch:
Include 3 and Include 8

remainingSum = 0.

Base Case:
Return true.

Return Journey:

true propagates back through recursive calls.

Once an Include or Exclude branch returns true,
the remaining search is unnecessary.

Time Complexity:
O(2^N)

In the worst case, both choices are explored
for every element.

Auxiliary Space Complexity:
O(N)

Maximum recursion depth is N + 1.

Important Observations:

1. Same Include/Exclude decision structure.
2. We are checking existence, not generating subsets.
3. Boolean return type represents the answer.
4. remainingSum represents the sum still required.
5. remainingSum == 0 means success.
6. index == arr.size() without achieving target means failure.
7. Logical OR connects Include and Exclude results.
8. Early return avoids unnecessary exploration.
9. The condition arr[index] <= remainingSum is valid
   because this implementation assumes nonnegative elements.
10. Negative numbers require a different approach to this check.
*/