
#include <iostream>
using namespace std;

bool isPerfectSquare(int num)
{
    int low = 1;
    int high = num;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Use long long to prevent integer overflow
        long long square = 1LL * mid * mid;

        if (square == num)
        {
            return true;
        }

        if (square < num)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return false;
}

int main()
{
    int num;

    cout << "Enter a positive integer: ";
    cin >> num;

    if (num <= 0)
    {
        cout << "Please enter a positive integer.\n";
        return 0;
    }

    if (isPerfectSquare(num))
        cout << num << " is a perfect square.\n";
    else
        cout << num << " is not a perfect square.\n";

    return 0;
}

/*
Sample Input:
16

Expected Output:
Enter a positive integer: 16
16 is a perfect square.

More Test Cases:
Input: 25  -> true
Input: 14  -> false
Input: 1   -> true
Input: 2   -> false
Input: 100 -> true

Time Complexity: O(log num)
Space Complexity: O(1)

Revision:
1. Search for an integer whose square equals num.
2. Square smaller than num -> search right.
3. Square greater than num -> search left.
4. Exact match -> true.
5. Search exhausted -> false.
6. Use 1LL to prevent multiplication overflow.
*/
