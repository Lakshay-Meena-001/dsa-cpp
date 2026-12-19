
/*
Question:
An increasing Arithmetic Progression has exactly one missing
internal element. Find it using Binary Search.

Input:
arr = [2, 5, 11, 14]

Output:
8

Approach:
1. Calculate common difference.
2. Find the first index where actual != expected.
3. Use Binary Search on this mismatch boundary.
4. Missing element = firstTerm + index * difference.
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

    int low = 1;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        int expected = arr[0] + mid * difference;

        if (arr[mid] == expected)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    if (low == n)
    {
        return -1;
    }

    return arr[0] + low * difference;
}

int main()
{
    vector<int> arr = {2, 5, 11, 14};

    cout << findMissingElement(arr);

    return 0;
}

/*
Pattern Used:
Binary Search on First Mismatch.

Step-by-Step Algorithm:
1. Calculate common difference from first two elements.
2. Set low = 1 and high = n - 1.
3. Calculate mid and its expected AP value.
4. If actual == expected, search right.
5. Otherwise, search left for the first mismatch.
6. Calculate the missing element using the final low index.

Dry Run:
arr = [2, 5, 11, 14]
difference = 3

low = 1, high = 3
mid = 2
expected = 2 + 2 * 3 = 8
actual = 11

Mismatch found.
high = mid - 1 = 1

low = 1, high = 1
mid = 1
expected = 2 + 1 * 3 = 5
actual = 5

Match.
low = mid + 1 = 2

Loop ends.
Missing = 2 + 2 * 3 = 8

Time Complexity: O(log n)
Space Complexity: O(1)

Important:
- Assumes exactly one internal element is missing.
- First two elements must be present.
- Assumes an increasing AP with positive difference.
- Returns -1 if no mismatch is found.
- Large values may cause integer overflow.

Learning:
Equal means the missing element is on the right.
Mismatch means the missing element is at or on the left.
Find the first mismatch using Binary Search.
*/
