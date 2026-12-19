
/*
Question:
Given a sorted array and a target element, find the target's
index using Recursive Binary Search.

Input:
arr = {10, 20, 30, 40, 50, 60, 70}
target = 60

Output:
Target found at index: 5

Approach:
1. Calculate the middle index.
2. Compare the middle element with the target.
3. If equal, return the middle index.
4. If the middle element is smaller, search the right half.
5. If the middle element is greater, search the left half.
6. If the search range becomes empty, return -1.
*/

#include <iostream>
#include <vector>
using namespace std;


// Recursive Binary Search Function
int binarySearch(vector<int>& arr, int low, int high, int target)
{
    // Base Case: Search range becomes empty
    if (low > high)
    {
        return -1;
    }

    // Calculate the middle index safely
    int mid = low + (high - low) / 2;

    // Check whether the middle element is the target
    if (arr[mid] == target)
    {
        return mid;
    }

    // Recursive Call: Search the right half
    if (arr[mid] < target)
    {
        return binarySearch(arr, mid + 1, high, target);
    }

    // Recursive Call: Search the left half
    else
    {
        return binarySearch(arr, low, mid - 1, target);
    }
}


int main()
{
    vector<int> arr = {10, 20, 30, 40, 50, 60, 70};

    int target = 60;

    // Initial search range
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;

    // Initial Recursive Call
    int result = binarySearch(arr, low, high, target);

    // Print the result
    if (result == -1)
    {
        cout << "Target not found" << endl;
    }
    else
    {
        cout << "Target found at index: " << result << endl;
    }

    return 0;
}


/*
THEORY

Pattern Used:
1. Divide and Conquer
2. Range as State
3. Recursive Binary Search
4. Early Stopping
5. Return Propagation

Dry Run:

arr = {10, 20, 30, 40, 50, 60, 70}
target = 60

Initial Call:
binarySearch(arr, 0, 6, 60)

Call Flow:

Call 1:
low = 0
high = 6
mid = 3

arr[3] = 40

40 < 60

Search Right Half:

binarySearch(arr, 4, 6, 60)


Call 2:
low = 4
high = 6
mid = 5

arr[5] = 60

60 == 60

Target Found!

Return 5.


Return Journey:

binarySearch(arr, 4, 6, 60) -> 5

binarySearch(arr, 0, 6, 60) -> 5

Final Answer:
5


Important Observations:

1. Binary Search requires a sorted array.

2. We maintain two boundaries:
   low and high.

3. Every recursive call reduces the search range
   approximately by half.

4. We use mid + 1 and mid - 1 because the
   middle element has already been checked.

5. The condition low > high indicates that
   the target does not exist in the array.

6. The midpoint formula:
   low + (high - low) / 2

   avoids the potential integer overflow
   of (low + high) / 2.

7. If duplicate elements exist, this implementation
   may return any one matching index.
   It does not guarantee first or last occurrence.


Time Complexity:

Best Case: O(1)
Target is found at the first midpoint.

Worst Case: O(log N)
Search space is halved at every recursive call.


Auxiliary Space Complexity:

O(log N)

Due to recursive call stack.


Array Modification:
No. Original array remains unchanged.

*/
