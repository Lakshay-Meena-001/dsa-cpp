
#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

// 1. Iterative Binary Search
// Inclusive interval: [low, high]

int iterativeInclusive(const vector<int> &arr, int target)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high)
    {
        int mid = midpoint(low, high);

        if (arr[mid] == target)
        {
            return mid;
        }

        else if (arr[mid] < target)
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

// 2. Recursive Binary Search
// Inclusive interval: [low, high]

int recursiveInclusive(const vector<int> &arr, int target, int low, int high)
{
    if (low > high)
    {
        return -1;
    }

    int mid = midpoint(low, high);

    if (arr[mid] == target)
    {
        return mid;
    }

    else if (arr[mid] < target)
    {
        return recursiveInclusive(arr, target, mid + 1, high);
    }

    else
    {
        return recursiveInclusive(arr, target, low, mid - 1);
    }
}

// 3. Candidate Convergence
// Finds the first occurrence of target.

int candidateConvergence(const vector<int> &arr, int target)
{
    if (arr.empty())
    {
        return -1;
    }

    int low = 0;
    int high = arr.size() - 1;

    while (low < high)
    {
        int mid = midpoint(low, high);

        if (arr[mid] < target)
        {
            low = mid + 1;
        }

        else
        {
            high = mid;
        }
    }

    if (arr[low] == target)
    {
        return low;
    }

    return -1;
}

// 4. Half-Open Binary Search
// Interval: [low, high)

int halfOpenBinarySearch(const vector<int> &arr, int target)
{
    int low = 0;
    int high = arr.size();

    while (low < high)
    {
        int mid = midpoint(low, high);

        if (arr[mid] == target)
        {
            return mid;
        }

        else if (arr[mid] < target)
        {
            low = mid + 1;
        }

        else
        {
            high = mid;
        }
    }

    return -1;
}

// 5. Lower Bound
// Finds first index where arr[index] >= target.
// Returns n if no such index exists.

int lowerBoundIndex(const vector<int> &arr, int target)
{
    int low = 0;
    int high = arr.size();

    while (low < high)
    {
        int mid = midpoint(low, high);

        if (arr[mid] < target)
        {
            low = mid + 1;
        }

        else
        {
            high = mid;
        }
    }

    return low;
}

// Main function

int main()
{
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38};

    int target = 23;

    cout << "Target: " << target << "\n\n";

    cout << "1. Iterative Binary Search: "
         << iterativeInclusive(arr, target) << '\n';

    cout << "2. Recursive Binary Search: "
         << recursiveInclusive(arr, target, 0, arr.size() - 1) << '\n';

    cout << "3. Candidate Convergence: "
         << candidateConvergence(arr, target) << '\n';

    cout << "4. Half-Open Binary Search: "
         << halfOpenBinarySearch(arr, target) << '\n';

    cout << "5. Lower Bound: "
         << lowerBoundIndex(arr, target) << '\n';

    return 0;
}
