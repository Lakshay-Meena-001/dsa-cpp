
#include <iostream>
#include <vector>
using namespace std;

// Returns the first index where arr[index] >= target.
int lowerBound(const vector<int> &arr, int target)
{
    int n = arr.size();

    int left = 0;
    int right = n;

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

// Returns the first index where arr[index] > target.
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
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
    }

    return left;
}

// Counts how many times target occurs in the sorted array.
int countOccurrences(const vector<int> &arr, int target)
{
    int first = lowerBound(arr, target);
    int afterLast = upperBound(arr, target);

    return afterLast - first;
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

    int answer = countOccurrences(arr, target);

    cout << "Occurrences of " << target
         << ": " << answer << endl;

    return 0;
}
