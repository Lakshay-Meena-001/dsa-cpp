
#include <iostream>
using namespace std;

int arrangeCoins(int n)
{
    int low = 0;
    int high = n;
    int ans = 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Calculate coins required for mid complete rows simple sum on first n natural numbers formula
        long long required = 1LL * mid * (mid + 1) / 2;

        if (required <= n)
        {
            // mid rows are possible, try more rows
            ans = mid;
            low = mid + 1;
        }
        else
        {
            // Not enough coins, try fewer rows
            high = mid - 1;
        }
    }

    return ans;
}

int main()
{
    int n;

    cout << "Enter number of coins: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Number of coins cannot be negative.\n";
        return 0;
    }

    cout << "Complete rows: " << arrangeCoins(n) << '\n';

    return 0;
}

/*
Sample Input:
8

Expected Output:
Enter number of coins: 8
Complete rows: 3

More Test Cases:
Input: 5  -> Output: 2
Input: 6  -> Output: 3
Input: 10 -> Output: 4
Input: 1  -> Output: 1
Input: 0  -> Output: 0

Time Complexity: O(log n)
Space Complexity: O(1)

Revision:
1. mid represents the number of complete rows.
2. Required coins = mid * (mid + 1) / 2.
3. If required <= n, mid is a valid answer.
4. Search right for more complete rows.
5. Otherwise, search left.
6. Use long long to prevent multiplication overflow.
*/
