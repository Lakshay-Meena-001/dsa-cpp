
#include <iostream>
#include <vector>
using namespace std;

// Returns the first index where arr[index] > x.
int upperBound(const vector<int> &arr, int x)
{
    int n = arr.size();

    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] > x)
        {
            // Current element is greater than x.
            // Search for an earlier position.
            right = mid;
        }
        else
        {
            // Current element is <= x.
            // It is a valid Floor candidate.
            left = mid + 1;
        }
    }

    return left;
}

// Returns the index of the largest element <= x.
// Returns -1 if no such element exists.
int findFloor(const vector<int> &arr, int x)
{
    int afterFloor = upperBound(arr, x);

    int floorIndex = afterFloor - 1;

    if (floorIndex < 0)
    {
        return -1;
    }

    return floorIndex;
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

    int answer = findFloor(arr, x);

    cout << "Floor Index: " << answer << endl;

    if (answer != -1)
    {
        cout << "Floor Value: " << arr[answer] << endl;
    }
    else
    {
        cout << "Floor does not exist." << endl;
    }

    return 0;
}
