
/*
Question:
Given a sorted array of rational numbers, find the target fraction.

Input:
arr = [1/4, 1/2, 2/3, 3/4]
target = 2/3

Output:
2

Approach:
1. Represent each fraction as {numerator, denominator}.
2. Compare fractions using cross multiplication.
3. Apply Binary Search on the sorted rational array.
*/

#include <iostream>
#include <vector>
using namespace std;

using Fraction = pair<long long, long long>;

int compareFractions(Fraction a, Fraction b)
{
    __int128 left = (__int128)a.first * b.second;
    __int128 right = (__int128)b.first * a.second;

    if (left < right)
        return -1;

    if (left > right)
        return 1;

    return 0;
}

int searchRational(vector<Fraction> &arr, Fraction target)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        int result = compareFractions(arr[mid], target);

        if (result == 0)
        {
            return mid;
        }

        if (result < 0)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

int main()
{
    vector<Fraction> arr = {
        {1, 4}, {1, 2}, {2, 3}, {3, 4}};

    Fraction target = {2, 3};

    cout << searchRational(arr, target);

    return 0;
}

/*
Pattern Used:
Binary Search + Rational Number Comparison.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. Compare arr[mid] with target using cross multiplication.
4. If equal, return mid.
5. If arr[mid] is smaller, search right.
6. Otherwise, search left.
7. If target is absent, return -1.

Dry Run:
arr = [1/4, 1/2, 2/3, 3/4]
target = 2/3

low = 0, high = 3
mid = 1
arr[mid] = 1/2

Compare:
1 * 3 = 3
2 * 2 = 4

3 < 4, so search right.
low = 2

low = 2, high = 3
mid = 2
arr[mid] = 2/3

Compare:
2 * 3 = 6
2 * 3 = 6

Equal. Return index 2.

Time Complexity: O(log n)
Space Complexity: O(1)

Important:
- Array must be sorted by rational value.
- Denominators must be positive and non-zero.
- Equivalent fractions are considered equal.
- If duplicates exist, any matching index may be returned.
- __int128 is supported by GCC/Clang, not standard MSVC.

Learning:
Binary Search works on rational values too.
Only the comparison operation changes.
*/
