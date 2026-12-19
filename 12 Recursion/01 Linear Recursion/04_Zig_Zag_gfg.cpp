
/*
Question:
Print the Zig-Zag pattern using recursion.

Input:
N = 2

Output:
2 1 1 1 2 1 1 1 2

Approach:
1. Check the base case.
2. Print n before the first recursive call.
3. Call the function with n - 1.
4. Print n after the first recursive call.
5. Make the second recursive call with n - 1.
6. Print n after the second recursive call.
*/

#include <iostream>
using namespace std;

// Prints the Zig-Zag pattern using recursion.
void printZigZag(int n)
{
    // Base Case:
    if (n <= 0)
    {
        return;
    }

    // Before-call work:
    cout << n << " ";

    // First recursive call.
    printZigZag(n - 1);

    // Work between recursive calls:
    cout << n << " ";

    // Second recursive call.
    printZigZag(n - 1);

    // After-call work:
    cout << n << " ";
}

int main()
{
    int n = 2;

    printZigZag(n);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Tree Recursion
Two Recursive Calls
Before-Call Work
Between-Calls Work
After-Call Work

Dry Run:

n = 2

printZigZag(2)
    Print 2

    First call: printZigZag(1)
        Print 1
        First call: printZigZag(0)
            Return
        Print 1
        Second call: printZigZag(0)
            Return
        Print 1

    Print 2

    Second call: printZigZag(1)
        Print 1
        First call: printZigZag(0)
            Return
        Print 1
        Second call: printZigZag(0)
            Return
        Print 1

    Print 2

Output:
2 1 1 1 2 1 1 1 2

Time Complexity:
O(2^N)

Recurrence:
T(N) = 2T(N - 1) + O(1)

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is N.

Important:
1. Each function call makes two recursive calls.
2. The first print happens before recursion.
3. The second print happens between recursive calls.
4. The third print happens after both recursive calls.
5. The recursion forms a tree, not a single chain.
*/
