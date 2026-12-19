/*
Question:
Count the number of subsets whose sum equals K.

GFG: Count Subsets with Sum K

Input:
arr = {1, 2, 3, 3}
K = 6

Output:
3

Approach:
1. Start from index 0.
2. If remainingSum becomes zero, return 1.
3. If all elements are processed, return 0.
4. Explore Include and Exclude choices.
5. Add the results of both recursive calls.
*/

#include <iostream>
#include <vector>
using namespace std;

// Counts subsets having the required sum.
int countSubsets(
    vector<int> &arr,
    int index,
    int remainingSum)
{
    // Base Case 1:
    // A valid subset has been found.
    if (remainingSum == 0)
    {
        return 1;
    }

    // Base Case 2:
    // All elements have been processed.
    if (index == arr.size())
    {
        return 0;
    }

    // Include Choice:
    int include = 0;

    if (arr[index] <= remainingSum)
    {
        include = countSubsets(
            arr,
            index + 1,
            remainingSum - arr[index]);
    }

    // Exclude Choice:
    int exclude = countSubsets(
        arr,
        index + 1,
        remainingSum);

    // Combine both choices.
    return include + exclude;
}

int main()
{
    vector<int> arr = {1, 2, 3, 3};
    int K = 6;

    // Initial Recursive Call:
    int answer = countSubsets(arr, 0, K);

    cout << "Number of subsets with sum "
         << K << " = " << answer << endl;

    return 0;
}

/*
Pattern Used:
Include / Exclude Recursion
Counting Recursion
Index as State
Remaining Sum as State

Dry Run:

Array:
{1, 2, 3, 3}

K = 6

Valid subsets:

1. {1, 2, 3} using first 3
2. {1, 2, 3} using second 3
3. {3, 3}

Total = 3

Downward Journey:

At every index:
    Include current element.
    Exclude current element.

Base Cases:

remainingSum == 0:
    Return 1.

index == arr.size():
    Return 0.

Return Journey:

Each recursive call returns an integer.

include = number of valid subsets
          formed by including current element.

exclude = number of valid subsets
          formed by excluding current element.

Final Answer:
return include + exclude;

Time Complexity:
O(2^N)

Every element has two possible choices.

Auxiliary Space Complexity:
O(N)

Maximum recursion depth is N + 1.

Important Observations:

1. Boolean recursion checks existence.
2. Counting recursion counts valid possibilities.
3. Include and Exclude results are added.
4. Return type is int instead of bool.
5. Different indices containing equal values
   represent different selection choices.
6. This implementation assumes positive integers.
7. The base case ordering matters when K can be zero
   or the array contains zero-valued elements.
8. For very large counts, int may overflow.
9. Dynamic Programming can optimize repeated states,
   which we will study later.
*/