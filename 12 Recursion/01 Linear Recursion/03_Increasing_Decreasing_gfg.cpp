/*
Question:
Print numbers from 1 to N in increasing order,
followed by N to 1 in decreasing order using recursion.

Input:
N = 5

Output:
1 2 3 4 5 5 4 3 2 1

Approach:
1. Check the base case.
2. Print n before the recursive call.
3. Make a recursive call with n + 1.
4. Print n again after the recursive call returns.
*/

#include <iostream>
using namespace std;

// Prints increasing and then decreasing sequence.
void printIncreasingDecreasing(int n, int current = 1)
{
    // Base Case:
    if (current > n)
    {
        return;
    }

    // Before-Call Work:
    // Prints during the downward journey.
    cout << current << " ";

    // Recursive Call:
    // Move towards the next number.
    printIncreasingDecreasing(n, current + 1);

    // After-Call Work:
    // Prints during the return journey.
    cout << current << " ";
}

int main()
{
    int n = 5;

    printIncreasingDecreasing(n);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
One Recursive Call
Before-Call Work
After-Call Work
Recursive Descent
Return / Unwinding

Dry Run:

n = 5

Downward Journey:

printIncreasingDecreasing(5, 1)
    Print 1
    printIncreasingDecreasing(5, 2)
        Print 2
        printIncreasingDecreasing(5, 3)
            Print 3
            printIncreasingDecreasing(5, 4)
                Print 4
                printIncreasingDecreasing(5, 5)
                    Print 5
                    printIncreasingDecreasing(5, 6)
                        Base Case -> Return

Unwinding Journey:

current = 5 -> Print 5
current = 4 -> Print 4
current = 3 -> Print 3
current = 2 -> Print 2
current = 1 -> Print 1

Output:
1 2 3 4 5 5 4 3 2 1

Time Complexity:
O(N)

There are N effective recursive calls.
Each call performs constant-time work.

Auxiliary Space Complexity:
O(N)

Maximum N active recursive calls are stored
in the call stack.

Important:
Before-Call Work executes during recursive descent.
After-Call Work executes during recursion unwinding.

This is the fundamental concept of:
Increasing + Decreasing Recursion.
*/