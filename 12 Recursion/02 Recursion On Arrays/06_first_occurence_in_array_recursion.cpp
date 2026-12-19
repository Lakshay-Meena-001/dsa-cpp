
/*
Question:
Find the first occurrence of a target element
in an array using recursion.

Input:
arr = {10, 20, 30, 20, 40, 20}
target = 20

Output:
1

Approach:
Check elements from left to right.
If the current element matches the target,
return its index immediately.
If the array ends, return -1.
*/

#include <iostream>
#include <vector>
using namespace std;

// Recursive function to find first occurrence
int firstOccurrence(vector<int> &arr, int index, int target)
{
    // Base Case 1:
    // If the entire array is checked and target is not found.
    if (index == arr.size())
    {
        return -1;
    }

    // Base Case 2:
    // If current element matches the target,
    // return the current index.
    if (arr[index] == target)
    {
        return index;
    }

    // Recursive Call:
    // Search in the remaining array.
    return firstOccurrence(arr, index + 1, target);
}

int main()
{
    vector<int> arr = {10, 20, 30, 20, 40, 20};
    int target = 20;

    int answer = firstOccurrence(arr, 0, target);

    cout << "First occurrence index: " << answer << endl;

    return 0;
}

/*
THEORY:

Pattern Used:
Linear Recursion + Index Return + Early Stopping.

Dry Run:
Array = {10, 20, 30, 20, 40, 20}
Target = 20

Downward Calls:
firstOccurrence(0, 20)
    firstOccurrence(1, 20)
        arr[1] == 20
        return 1

Return Journey:
firstOccurrence(1, 20) returns 1
firstOccurrence(0, 20) returns 1

Final Answer: 1

Call Flow:
Each call checks one element from left to right.
If the target matches, return the current index.
Otherwise, call the function for the next index.

Base Cases:
1. index == arr.size() -> return -1
2. arr[index] == target -> return index

Time Complexity:
Best Case: O(1)
Worst Case: O(N)

Auxiliary Space Complexity:
Worst Case: O(N) recursive stack.
Best Case: O(1) when the first element matches.

Important Observations:
1. The original array is not modified.
2. No extra array is created.
3. The function returns an int.
4. Left-to-right traversal guarantees first occurrence.
5. Search stops immediately after the first match.
*/
