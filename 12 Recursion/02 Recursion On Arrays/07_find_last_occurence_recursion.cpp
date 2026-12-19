
/*
Question:
Find the last occurrence of a target element
in an array using recursion.

Input:
arr = {10, 20, 30, 20, 40, 20}
target = 20

Output:
5

Approach:
Search from right to left.
If the current element matches the target,
return its index immediately.
If index becomes negative, return -1.
*/

#include <iostream>
#include <vector>
using namespace std;

// Recursive function to find last occurrence
int lastOccurrence(vector<int> &arr, int index, int target)
{
    // Base Case:
    // If the entire array is checked and target is not found.
    if (index < 0)
    {
        return -1;
    }

    // Match Case:
    // First match from the right is the last occurrence.
    if (arr[index] == target)
    {
        return index;
    }

    // Recursive Call:
    // Search in the remaining left portion.
    return lastOccurrence(arr, index - 1, target);
}

int main()
{
    vector<int> arr = {10, 20, 30, 20, 40, 20};
    int target = 20;

    // Handle empty array separately.
    int answer = -1;

    if (!arr.empty())
    {
        answer = lastOccurrence(arr, arr.size() - 1, target);
    }

    cout << "Last occurrence index: " << answer << endl;

    return 0;
}

/*
THEORY:

Pattern Used:
Linear Recursion + Reverse Direction + Early Stopping.

Dry Run:
Array = {10, 20, 30, 20, 40, 20}
Target = 20

Downward Calls:
lastOccurrence(5, 20)
    arr[5] == 20
    return 5

Return Journey:
lastOccurrence(5, 20) returns 5

Final Answer: 5

Call Flow:
Start from the last index.
Check the current element.
If it matches, return the current index.
Otherwise, recursively move to index - 1.

Base Case:
index < 0 -> return -1

Time Complexity:
Best Case: O(1)
Worst Case: O(N)

Auxiliary Space Complexity:
Worst Case: O(N) recursive stack.
Best Case: O(1) when the last element matches.

Important Observations:
1. The original array is not modified.
2. No extra array is created.
3. The function returns an int.
4. Right-to-left traversal guarantees last occurrence.
5. Search stops immediately after the first match
   from the right.
6. Empty array is handled separately.
*/
