
#include <iostream>
#include <vector>
using namespace std;

// Search in an ascending sorted array
// Uses early termination

int orderedLinearSearch(const vector<int>& arr, int target)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        // Target found
        if (arr[i] == target)
        {
            return i;
        }

        // Current element is greater than target
        // Remaining elements will also be greater
        if (arr[i] > target)
        {
            return -1;
        }
    }

    // Target not found
    return -1;
}

int main()
{
    vector<int> arr = {10, 20, 30, 40, 50, 60, 70};

    int target = 45;

    int result = orderedLinearSearch(arr, target);

    if (result != -1)
    {
        cout << "Element found at index: " << result << endl;
    }
    else
    {
        cout << "Element not found" << endl;
    }

    return 0;
}
