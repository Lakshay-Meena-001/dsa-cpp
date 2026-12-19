
/*
Question:
Print odd numbers from 1 to N in increasing order,
followed by even numbers from N to 1 in decreasing order.

Input:
N = 10

Output:
1 3 5 7 9 10 8 6 4 2

Approach:
1. Check the base case.
2. Print n before the recursive call if n is odd.
3. Make one recursive call with n - 1.
4. Print n after the recursive call if n is even.
*/

#include <iostream>
using namespace std;

// Prints odd numbers in increasing order
// and even numbers in decreasing order.
void printOddEven(int n)
{
    // Base Case:
    if (n <= 0)
    {
        return;
    }

    // Before-call work:
    // Print odd numbers during the downward journey.
    if (n % 2 != 0)
    {
        cout << n << " ";
    }

    // Recursive Call:
    printOddEven(n - 1);

    // After-call work:
    // Print even numbers during the return journey.
    if (n % 2 == 0)
    {
        cout << n << " ";
    }
}

int main()
{
    int n = 10;

    printOddEven(n);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
One Recursive Call
Before-Call Work
After-Call Work
Conditional Printing

Dry Run:

N = 5

Downward Journey:

n = 5 -> Odd -> Print 5
n = 4 -> Even -> Skip
n = 3 -> Odd -> Print 3
n = 2 -> Even -> Skip
n = 1 -> Odd -> Print 1
n = 0 -> Base Case -> Return

Output so far:
5 3 1

Return Journey:

n = 1 -> Odd -> Skip
n = 2 -> Even -> Print 2
n = 3 -> Odd -> Skip
n = 4 -> Even -> Print 4
n = 5 -> Odd -> Skip

Final Output:
5 3 1 2 4

Time Complexity:
O(N)
There are N effective recursive calls.

Auxiliary Space Complexity:
O(N)
Maximum N active recursive calls are stored
in the call stack.

Important:
1. Odd numbers are printed before recursion.
2. Even numbers are printed after recursion.
3. Each call makes exactly one recursive call.
4. Conditional work controls which numbers are printed.
*/
