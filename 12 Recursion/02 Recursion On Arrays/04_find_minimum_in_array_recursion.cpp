
/*
Question:
Find the minimum element in an array using recursion.

Input:
arr = {8, 3, 12, 5, 2, 9}

Output:
2

Approach:
Compare the current element with the minimum
element of the remaining array. Return the smaller value.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Recursive function to find minimum element
int findMin(vector<int> &arr, int index)
{
    // Base Case:
    // If only the last element remains,
    // it is the minimum of the remaining array.
    if (index == arr.size() - 1)
    {
        return arr[index];
    }

    // Recursive Call:
    // Find minimum in the remaining array.
    int remainingMin = findMin(arr, index + 1);

    // Return Propagation:
    // Compare current element with remaining minimum.
    return min(arr[index], remainingMin);
}

int main()
{
    vector<int> arr = {8, 3, 12, 5, 2, 9};

    // Handle empty array separately.
    if (arr.empty())
    {
        cout << "Array is empty. Minimum does not exist." << endl;
        return 0;
    }

    int answer = findMin(arr, 0);

    cout << "Minimum element: " << answer << endl;

    return 0;
}

/*
THEORY:

Pattern Used:
Linear Recursion + Return Propagation.

Dry Run:
Array = {8, 3, 12, 5, 2, 9}

Downward Calls:
findMin(0)
    findMin(1)
        findMin(2)
            findMin(3)
                findMin(4)
                    findMin(5)
                        return 9

Return Journey:
findMin(4) = min(2, 9)  = 2
findMin(3) = min(5, 2)  = 2
findMin(2) = min(12, 2) = 2
findMin(1) = min(3, 2)  = 2
findMin(0) = min(8, 2)  = 2

Final Answer: 2

Call Flow:
Each call processes one index and makes
exactly one recursive call for the next index.

Return Journey:
Each suspended call compares its current element
with the answer returned by the smaller problem.

Time Complexity:
O(N) — Every array element is processed once.

Auxiliary Space Complexity:
O(N) — Recursive call stack.
There are N calls for a non-empty array.

Important Observations:
1. The original array is not modified.
2. No extra array is created.
3. The recursive function returns an int.
4. The comparison happens after the recursive call.
5. Empty array must be handled separately.
*/
