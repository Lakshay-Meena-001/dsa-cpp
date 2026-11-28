
#include <iostream>
#include <vector>
using namespace std;

// Returns the first index where arr[index] > target.
// Returns n if no such element exists.
int upperBound(const vector<int> &arr, int target)
{
    int n = arr.size();

    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] > target)
        {
            // Current element is a valid candidate.
            // Search for an earlier valid position.
            right = mid;
        }
        else
        {
            // Current element is less than or equal
            // to target, so search on the right.
            left = mid + 1;
        }
    }

    return left;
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

    int target;

    cout << "Enter target: ";
    cin >> target;

    int answer = upperBound(arr, target);

    cout << "Upper Bound Index: " << answer << endl;

    if (answer < n)
    {
        cout << "Upper Bound Value: " << arr[answer] << endl;
    }
    else
    {
        cout << "No element strictly greater than target."
             << endl;
    }

    return 0;
}
