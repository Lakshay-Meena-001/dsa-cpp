
#include <iostream>
#include <vector>
using namespace std;

// Find the first occurrence of target

int findFirstOccurrence(const vector<int> &arr, int target)
{
    int n = arr.size();

    // Traverse from left to right
    for (int i = 0; i < n; i++)
    {
        // First matching element
        if (arr[i] == target)
        {
            return i;
        }
    }

    // Target not found
    return -1;
}

int findLastOccurrence(const vector<int> &arr, int target)
{
    int n = arr.size();

    // Stores the latest matching index
    int lastIndex = -1;

    // Traverse the complete array
    for (int i = 0; i < n; i++)
    {
        // Update whenever target is found
        if (arr[i] == target)
        {
            lastIndex = i;
        }
    }

    return lastIndex;
}

int main()
{
    vector<int> arr = {10, 20, 30, 20, 40, 20, 50};

    int target = 20;

    int firstOccurence = findFirstOccurrence(arr, target);
    
    int lastOccurence = findLastOccurrence(arr, target);

    cout << "First occurrence: " << firstOccurence << endl;

    cout << "Last occurrence: " << lastOccurence << endl;

    return 0;
}
