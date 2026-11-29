
#include <iostream>
#include <vector>
using namespace std;

// Finds the index of the minimum element.
int findPivot(vector<int> &arr)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] > arr[high])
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

// Returns rotation count in the requested direction.
int findRotationCount(vector<int> &arr, string direction)
{
    int n = arr.size();

    if (n <= 1)
    {
        return 0;
    }

    int pivot = findPivot(arr);

    if (direction == "right")
    {
        return pivot;
    }

    if (direction == "left")
    {
        return (n - pivot) % n;
    }

    return -1; // Invalid direction.
}

int main()
{
    vector<int> arr = {3, 4, 5, 1, 2};

    cout << "Right rotations: "
         << findRotationCount(arr, "right") << endl;

    cout << "Left rotations: "
         << findRotationCount(arr, "left") << endl;

    return 0;
}
