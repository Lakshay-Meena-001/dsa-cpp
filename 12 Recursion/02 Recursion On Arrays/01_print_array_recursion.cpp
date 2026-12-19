
/*
Question:
Print all elements of an array using recursion.

Input:
arr = {10, 20, 30, 40, 50}

Output:
10 20 30 40 50

Approach:
1. Start from index 0.
2. If index == array size, stop.
3. Print the current array element.
4. Recursively process the next index.
*/

#include <iostream>
#include <vector>
using namespace std;

// Prints all array elements recursively.
void printArray(vector<int> &arr, int index)
{
    // Base Case:
    // All array elements have been processed.
    if (index == arr.size())
    {
        return;
    }

    // Current Element Processing:
    cout << arr[index] << " ";

    // Recursive Call:
    // Process the remaining array.
    printArray(arr, index + 1);
}

int main()
{
    vector<int> arr = {10, 20, 30, 40, 50};

    // Initial Recursive Call:
    printArray(arr, 0);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
Single Recursive Call
Index as State
Forward Traversal
Pre-recursion Processing
Void Recursion

Dry Run:

Array:
{10, 20, 30, 40, 50}

Initial Call:
printArray(arr, 0)

Downward Journey:

printArray(0)
    Print 10
    Call printArray(1)

printArray(1)
    Print 20
    Call printArray(2)

printArray(2)
    Print 30
    Call printArray(3)

printArray(3)
    Print 40
    Call printArray(4)

printArray(4)
    Print 50
    Call printArray(5)

printArray(5)
    Base Case: index == arr.size()
    Return

Output:
10 20 30 40 50

Return Journey:

printArray(5) -> Return
printArray(4) -> Return
printArray(3) -> Return
printArray(2) -> Return
printArray(1) -> Return
printArray(0) -> Return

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
2. Each call processes one array element.
3. index + 1 moves towards the base case.
4. Printing happens before the recursive call.
5. Therefore, elements are printed in forward order.
6. No return value is required because the function is void.
7. The array is passed by reference to avoid copying.
8. Empty arrays are also handled correctly.
9. Recursion uses additional call-stack memory.
10. C++ does not guarantee tail-call optimization,
    so do not assume the recursive stack will be eliminated.
*/
