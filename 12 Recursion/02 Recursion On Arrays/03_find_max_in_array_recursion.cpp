
/*
Question:
Find the maximum element in an array using recursion.

Input:
arr = {4, 9, 2, 15, 7, 3}

Output:
15

Approach:
Compare the current element with the maximum element
of the remaining array. Return the larger value.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Recursive function to find maximum element
int findMax(vector<int> &arr, int index)
{
    // Base Case:
    // If only the last element remains,
    // it is the maximum of the remaining array.
    if (index == arr.size() - 1)
    {
        return arr[index];
    }

    // Recursive Call:
    // Find maximum in the remaining array.
    int remainingMax = findMax(arr, index + 1);

    // Return Propagation:
    // Compare current element with remaining maximum.
    return max(arr[index], remainingMax);
}

int main()
{
    vector<int> arr = {4, 9, 2, 15, 7, 3};

    // Handle empty array separately.
    if (arr.empty())
    {
        cout << "Array is empty. Maximum does not exist." << endl;
        return 0;
    }

    int answer = findMax(arr, 0);

    cout << "Maximum element: " << answer << endl;

    return 0;
}

/*
THEORY:

Pattern Used:
Linear Recursion + Return Propagation.

Dry Run:
Array = {4, 9, 2, 15, 7, 3}

Downward Calls:
findMax(0)
    findMax(1)
        findMax(2)
            findMax(3)
                findMax(4)
                    findMax(5)
                        return 3

Return Journey:
findMax(4) = max(7, 3)  = 7
findMax(3) = max(15, 7) = 15
findMax(2) = max(2, 15) = 15
findMax(1) = max(9, 15) = 15
findMax(0) = max(4, 15) = 15

Final Answer: 15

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
