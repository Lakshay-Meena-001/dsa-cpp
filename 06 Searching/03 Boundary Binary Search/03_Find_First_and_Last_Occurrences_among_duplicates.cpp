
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

// Returns {first occurrence, last occurrence}.
// Returns {-1, -1} if target is not present.
pair<int, int> findFirstAndLast(const vector<int> &arr, int target)
{
    int n = arr.size();

    int first = lowerBound(arr, target);

    // Check whether target actually exists.
    if (first == n || arr[first] != target)
    {
        return {-1, -1};
    }
    // upper bound strictly greater uske niche wal aelement target hi hoga to -1 kiya 
    int last = upperBound(arr, target) - 1;

    return {first, last};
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

    pair<int, int> answer = findFirstAndLast(arr, target);

    cout << "First Occurrence: " << answer.first << endl;
    cout << "Last Occurrence: " << answer.second << endl;

    return 0;
}
