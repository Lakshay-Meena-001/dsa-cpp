
#include <iostream>
#include <vector>
using namespace std;

// Sentinel Linear Search
int sentinelLinearSearch(vector<int> &arr, int target)
{
    int n = arr.size();

    // Step 1: Add target as a temporary sentinel
    arr.push_back(target);

    // Step 2: Search without checking i < n
    int i = 0;

    while (arr[i] != target)
    {
        i++;
    }

    // Step 3: Restore the original array
    arr.pop_back();

    // Step 4: Check whether target was in original array
    if (i == n)
    {
        return -1;
    }

    return i;
}

int main()
{
    vector<int> arr = {10, 20, 30, 40, 50};

    int target = 30;

    int result = sentinelLinearSearch(arr, target);

    if (result != -1)
    {
        cout << "Element found at index: " << result << endl;
    }
    else
    {
        cout << "Element not found" << endl;
    }

    // Verify that original array is restored
    cout << "Array after searching: ";

    for (int value : arr)
    {
        cout << value << " ";
    }

    cout << endl;

    return 0;
}
