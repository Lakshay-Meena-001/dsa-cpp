
/*
Question:
Print all elements of an array in reverse order using recursion.

Input:
arr = {10, 20, 30, 40, 50}

Output:
50 40 30 20 10

Approach:
1. Start from index 0.
2. If index == array size, stop.
3. Recursively process the remaining array.
4. Print the current element after the recursive call.
*/

#include <iostream>
#include <vector>
using namespace std;

// Prints array elements in reverse order recursively.
void reversePrint(vector<int> &arr, int index)
{
    // Base Case:
    // All array elements have been traversed.
    if (index == arr.size())
    {
        return;
    }

    // Recursive Call:
    // First process the remaining array.
    reversePrint(arr, index + 1);

    // Post-recursion Processing:
    // Print the current element during return.
    cout << arr[index] << " ";
}

int main()
{
    vector<int> arr = {10, 20, 30, 40, 50};

    // Initial Recursive Call:
    reversePrint(arr, 0);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
Single Recursive Call
Index as State
Forward Traversal
Post-recursion Processing
Return Journey / Stack Unwinding

Dry Run:

Array:
{10, 20, 30}

Initial Call:
reversePrint(arr, 0)

Downward Journey:

reversePrint(0)
    Call reversePrint(1)
    Printing 10 is pending.

reversePrint(1)
    Call reversePrint(2)
    Printing 20 is pending.

reversePrint(2)
    Call reversePrint(3)
    Printing 30 is pending.

reversePrint(3)
    Base Case: index == arr.size()
    Return.

Return Journey:

reversePrint(2)
    Print 30.

reversePrint(1)
    Print 20.

reversePrint(0)
    Print 10.

Output:
30 20 10

Time Complexity:
O(N)

Every array element is printed exactly once.
There are N + 1 function calls, including the base case.

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is N + 1,
which is O(N).

Important:
1. Index is the recursive state.
2. Traversal moves forward using index + 1.
3. Printing happens after the recursive call.
4. Therefore, elements are printed in reverse order.
5. The original array remains unchanged.
6. No extra reversed array is created.
7. The function does not require a return value.
8. Empty arrays are handled correctly.
9. This is not tail recursion because work remains
   after the recursive call returns.
10. Recursive stack space is O(N).
*/
