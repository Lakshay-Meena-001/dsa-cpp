
#include <iostream>
#include <vector>
using namespace std;

// Function: Performs Linear Search
// Returns the index if target is found.
// Returns -1 if target is not present.

int linearSearch(const vector<int> &arr, int target)
{
    int n = arr.size();

    // Traverse the array from beginning to end
    for (int i = 0; i < n; i++)
    {
        // Check whether current element matches target
        if (arr[i] == target)
        {
            return i;
        }
    }

    // Target was not found
    return -1;
}

int main()
{
    vector<int> arr = {40, 10, 80, 20, 60};

    int target = 20;

    int result = linearSearch(arr, target);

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
