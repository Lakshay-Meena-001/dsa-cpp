
#include <iostream>
#include <vector>
using namespace std;

// Returns the first index where arr[index] >= x.
int lowerBound(const vector<int>& arr, int x)
{
    int n = arr.size();

    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] >= x)
        {
            // Current element is a valid candidate.
            // Search for an earlier valid position.
            right = mid;
        }
        else
        {
            // Current element is smaller than x.
            left = mid + 1;
        }
    }

    return left;
}

// Returns the index of the smallest element >= x.
// Returns -1 if no such element exists.
int findCeil(const vector<int>& arr, int x)
{
    int n = arr.size();

    int ceilIndex = lowerBound(arr, x);

    if (ceilIndex == n)
    {
        return -1;
    }

    return ceilIndex;
}

int main()
{
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Invalid array size." << endl;
        return 0;
    }

    vector<int> arr(n);

    cout << "Enter sorted array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int x;

    cout << "Enter target: ";
    cin >> x;

    int answer = findCeil(arr, x);

    cout << "Ceil Index: " << answer << endl;

    if (answer != -1)
    {
        cout << "Ceil Value: " << arr[answer] << endl;
    }
    else
    {
        cout << "Ceil does not exist." << endl;
    }

    return 0;
}
