
/*
Question:
Nearly sorted array mein target ka index find karo.
Har element maximum 1 position displaced hai.

Input:
arr = [2, 1, 3, 5, 4]
target = 4

Output:
4

Approach:
Modified Binary Search.
Check mid - 1, mid and mid + 1.
If target is smaller, eliminate right region.
If target is greater, eliminate left region.
*/

#include <iostream>
#include <vector>
using namespace std;

int searchNearlySorted(vector<int> &arr, int target)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Check the middle element
        if (arr[mid] == target)
        {
            return mid;
        }

        // Check the previous element kyuki out of bounds check karna zaruri hai ki hum low se bahar na jaaye
        if (mid - 1 >= low && arr[mid - 1] == target)
        {
            return mid - 1;
        }

        // Check the next element kyuki out of bounds check karna zaruri hai ki hum high se bahar na jaaye
        if (mid + 1 <= high && arr[mid + 1] == target)
        {
            return mid + 1;
        }

        // Eliminate the impossible search region
        if (target < arr[mid])
        {
            high = mid - 2;
        }
        else
        {
            low = mid + 2;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {2, 1, 3, 5, 4};
    int target = 4;

    cout << searchNearlySorted(arr, target);

    return 0;
}

/*
Pattern Used:
Modified Binary Search on Nearly Sorted Array (K = 1).

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. Check arr[mid].
4. Check arr[mid - 1] if valid.
5. Check arr[mid + 1] if valid.
6. If target < arr[mid], move high = mid - 2.
7. Otherwise, move low = mid + 2.
8. Return -1 if target is absent.

Dry Run:
arr = [2, 1, 3, 5, 4]
target = 4

Iteration 1:
low = 0, high = 4
mid = 2

arr[mid] = 3
arr[mid - 1] = 1
arr[mid + 1] = 5

Target not found.

target > arr[mid]
low = mid + 2 = 4

Iteration 2:
low = 4, high = 4
mid = 4

arr[mid] = 4

Target found. Return 4.

Time Complexity: O(log n)
Space Complexity: O(1)

Important:
- Assumption: K = 1 and underlying sorted order is ascending.
- Check index boundaries before accessing neighbours.
- For K = 0, this becomes normal Binary Search.
- For general K, inspect up to 2K + 1 possible positions.
- This exact movement rule is specific to K = 1.

Learning:
We modified Binary Search using the displacement
guarantee instead of assuming perfect sorted order.
*/
