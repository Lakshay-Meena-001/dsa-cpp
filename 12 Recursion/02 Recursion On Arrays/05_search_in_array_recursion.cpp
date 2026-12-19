
/*
Question:
Search whether a target element exists in an array
using recursion.

Input:
arr = {10, 25, 30, 45, 60}
target = 30

Output:
true

Approach:
Check the current element.
If it matches the target, return true.
Otherwise, recursively search the remaining array.
If the array ends, return false.
*/

#include <iostream>
#include <vector>
using namespace std;

// Recursive function to search target in array
bool searchArray(vector<int>& arr, int index, int target)
{
    // Base Case 1:
    // If the entire array is checked and target is not found.
    if (index == arr.size())
    {
        return false;
    }

    // Base Case 2:
    // If current element matches the target.
    if (arr[index] == target)
    {
        return true;
    }

    // Recursive Call:
    // Search in the remaining array.
    return searchArray(arr, index + 1, target);
}

int main()
{
    vector<int> arr = {10, 25, 30, 45, 60};
    int target = 30;

    bool answer = searchArray(arr, 0, target);

    if (answer)
    {
        cout << "Target found" << endl;
    }
    else
    {
        cout << "Target not found" << endl;
    }

    return 0;
}

/*
THEORY:

Pattern Used:
Linear Recursion + Boolean Recursion + Early Stopping.

Dry Run:
Array = {10, 25, 30, 45, 60}
Target = 30

Downward Calls:
searchArray(0, 30)
    searchArray(1, 30)
        searchArray(2, 30)
            arr[2] == 30
            return true

Return Journey:
searchArray(2, 30) returns true
searchArray(1, 30) returns true
searchArray(0, 30) returns true

Final Answer: true

Call Flow:
Each call checks one element.
If the target matches, return true immediately.
Otherwise, move to the next index.

Base Cases:
1. index == arr.size() -> false
2. arr[index] == target -> true

Time Complexity:
Best Case: O(1)
Worst Case: O(N)

Auxiliary Space Complexity:
Worst Case: O(N) recursive stack.
Best Case: O(1) when the first element matches.

Important Observations:
1. The original array is not modified.
2. No extra array is created.
3. The function returns bool.
4. Search stops immediately after finding target.
5. Array does not need to be sorted.
*/
