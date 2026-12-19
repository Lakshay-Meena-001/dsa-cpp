/*
Question:
Given an array and a target element, find and print all indices
where the target element occurs using recursion.

Input:
arr = {10, 20, 10, 30, 10, 40}
target = 10

Output:
Element found at indices: 0 2 4

Approach:
1. Start traversing the array from index 0.
2. Check whether the current element equals the target.
3. If it matches, store the current index in the result vector.
4. Recursively move to the next index.
5. Stop when index reaches the array size.
*/

#include <iostream>
#include <vector>
using namespace std;

// Function to find all occurrences of target
void allOccurrences(vector<int> &arr, int index, int target, vector<int> &result)
{
    // Base Case: All array elements have been checked
    if (index == arr.size())
    {
        return;
    }

    // Check whether the current element matches the target
    if (arr[index] == target)
    {
        result.push_back(index);
    }

    // Recursive Call: Move to the next index
    allOccurrences(arr, index + 1, target, result);
}

int main()
{
    vector<int> arr = {10, 20, 10, 30, 10, 40};

    int target = 10;

    vector<int> result;

    // Handle the empty array case
    if (arr.empty())
    {
        cout << "No occurrence found";
        return 0;
    }

    // Initial Recursive Call
    allOccurrences(arr, 0, target, result);

    // Print all occurrence indices
    if (result.empty())
    {
        cout << "Element not found";
    }
    else
    {
        cout << "Element found at indices: ";

        for (int index : result)
        {
            cout << index << " ";
        }
    }

    cout << endl;

    return 0;
}

/*
========================================
THEORY
========================================

Pattern Used:
1. Linear Recursion
2. Index as State
3. Multiple Occurrences
4. Accumulator / Result Parameter
5. Pre-recursion Processing

Dry Run:

arr = {10, 20, 10, 30, 10, 40}
target = 10

Initial Call:
allOccurrences(arr, 0, 10, result)

Call Flow:

index = 0
arr[0] = 10
Match found -> result = {0}

index = 1
arr[1] = 20
No match -> result = {0}

index = 2
arr[2] = 10
Match found -> result = {0, 2}

index = 3
arr[3] = 30
No match -> result = {0, 2}

index = 4
arr[4] = 10
Match found -> result = {0, 2, 4}

index = 5
arr[5] = 40
No match -> result = {0, 2, 4}

index = 6
Base Case reached:
index == arr.size()

Return:
Function calls finish.

Final Result:
{0, 2, 4}


Important Observations:

1. We pass result by reference so every recursive call
   updates the same vector.

2. We do not return immediately after finding a match.
   Otherwise, we would find only one occurrence.

3. We process the current element before making the
   recursive call.

4. Therefore, indices are stored in increasing order.

5. If we stored indices after the recursive call,
   they would be collected in reverse order.


Time Complexity:
O(N)

Every array element is visited exactly once.
Each matching index is inserted into the result vector.

Auxiliary Space Complexity:
O(N) recursion stack in the worst case.

Output Space:
O(K), where K is the number of occurrences.

Total Additional Space:
O(N + K), including recursion stack and result vector.
========================================
*/