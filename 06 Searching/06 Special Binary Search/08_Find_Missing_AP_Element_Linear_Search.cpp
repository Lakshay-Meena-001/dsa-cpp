
/*
Question:
An Arithmetic Progression has exactly one missing internal element.
Find the missing element using Linear Search.

Input:
arr = [2, 5, 11, 14]

Output:
8

Approach:
1. Find common difference using first two elements.
2. Calculate expected element at every index.
3. Compare expected and actual elements.
4. First mismatch gives the missing element.
*/

#include <iostream>
#include <vector>
using namespace std;

int findMissingElement(vector<int> &arr)
{
    int n = arr.size();

    if (n < 2)
    {
        return -1;
    }

    int difference = arr[1] - arr[0];

    for (int i = 1; i < n; i++)
    {
        int nextTerm = arr[0] + i * difference;

        if (arr[i] != nextTerm)
        {
            return nextTerm;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {2, 5, 11, 14};

    cout << findMissingElement(arr);

    return 0;
}

/*
Pattern Used:
Linear Search + Arithmetic Progression Formula.

Step-by-Step Algorithm:
1. Calculate common difference from first two elements.
2. Traverse the array from index 1.
3. Calculate expected = firstTerm + i * difference.
4. Compare expected with arr[i].
5. If they differ, return expected.
6. If no mismatch exists, return -1.

Dry Run:
arr = [2, 5, 11, 14]
difference = 5 - 2 = 3

i = 1:
expected = 2 + 1 * 3 = 5
actual = 5
Equal. Continue.

i = 2:
expected = 2 + 2 * 3 = 8
actual = 11
Not equal. Missing element = 8.

Time Complexity: O(n)
Space Complexity: O(1)

Important:
- Assumes exactly one internal element is missing.
- First two elements must be present.
- Assumes an increasing AP with positive difference.
- Returns -1 if no mismatch is found.
- Integer overflow is possible for very large values.

Learning:
Generate the expected AP element at each index.
The first mismatch identifies the missing element.
*/
