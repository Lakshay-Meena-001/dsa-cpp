
#include <iostream>
#include <vector>
#include <utility>
using namespace std;

// First index where arr[index] >= target.
int lowerBound(const vector<int> &arr, int target)
{
    int left = 0;
    int right = arr.size();

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] >= target)
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
    }

    return left;
}

// First index where arr[index] > target.
int upperBound(const vector<int> &arr, int target)
{
    int left = 0;
    int right = arr.size();

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] > target)
        {
            right = mid;
        }
        else
        {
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

    int lower = lowerBound(arr, target);
    int upper = upperBound(arr, target);

    // First and last occurrence.
    int first = -1;
    int last = -1;

    if (lower < n && arr[lower] == target)
    {
        first = lower;
        last = upper - 1;
    }

    // Count occurrences.
    int count = upper - lower;

    // Floor and Ceil indices.
    int floorIndex = upper - 1;
    int ceilIndex = lower;

    if (floorIndex < 0)
    {
        floorIndex = -1;
    }

    if (ceilIndex == n)
    {
        ceilIndex = -1;
    }

    cout << "\n--- Boundary Results ---\n";

    cout << "Lower Bound Index: " << lower << endl;
    cout << "Upper Bound Index: " << upper << endl;

    cout << "First Occurrence: " << first << endl;
    cout << "Last Occurrence: " << last << endl;

    cout << "Count: " << count << endl;

    cout << "Floor Index: " << floorIndex << endl;
    cout << "Ceil Index: " << ceilIndex << endl;

    // Access values only after validating indices.
    if (floorIndex != -1)
    {
        cout << "Floor Value: " << arr[floorIndex] << endl;
    }
    else
    {
        cout << "Floor does not exist." << endl;
    }

    if (ceilIndex != -1)
    {
        cout << "Ceil Value: " << arr[ceilIndex] << endl;
    }
    else
    {
        cout << "Ceil does not exist." << endl;
    }

    return 0;
}
