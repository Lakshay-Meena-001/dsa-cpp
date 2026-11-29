#include <iostream>
#include <vector>
using namespace std;

int findKthPositive(const vector<int> &arr, int k)
{
    int n = arr.size();

    int left = 0;
    int right = n;

    /*
    arr = [2, 3, 4, 7, 11]

    Index = 3
    Value = 7

    Total positive numbers = 7
    Present array elements = 4

    Missing = 7 - 4 = 3
    */

    // Find the first index where missing count >= k.
    while (left < right)
    {
        int mid = left + (right - left) / 2;

        int missing = arr[mid] - (mid + 1);

        if (missing < k)
        {
            left = mid + 1;
        }
        else
        {
            right = mid;
        }
    }

    // Calculate the kth missing positive number.
    return left + k;
}

int main()
{
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<int> arr(n);

    cout << "Enter sorted distinct positive elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int k;

    cout << "Enter k: ";
    cin >> k;

    if (k <= 0)
    {
        cout << "k must be positive.\n";
        return 0;
    }

    cout << "Kth missing positive number: "
         << findKthPositive(arr, k) << '\n';

    return 0;
}