
/*
Question:
Print numbers from N to 1 using recursion.

Input:
N = 5

Output:
5 4 3 2 1

Approach:
1. Check the base case.
2. Print the current number.
3. Make one recursive call with n - 1.
*/

#include <iostream>
using namespace std;

// Prints numbers from N to 1 using recursion.
void printNTo1(int n)
{
    // Base Case:
    // Stop when n becomes 0 or negative.
    if (n <= 0)
    {
        return;
    }

    // Work:
    // Print the current number before the recursive call.
    cout << n << " ";

    // Recursive Call:
    // Reduce the problem size by 1.
    printNTo1(n - 1);
}

int main()
{
    int n = 5;

    printNTo1(n);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
One Recursive Call
Before-Call Work
Base -> Work -> Recursive Call
Head Recursion

Dry Run:
n = 5

Call 1: printNTo1(5)
        Print 5
        Call printNTo1(4)

Call 2: printNTo1(4)
        Print 4
        Call printNTo1(3)

Call 3: printNTo1(3)
        Print 3
        Call printNTo1(2)

Call 4: printNTo1(2)
        Print 2
        Call printNTo1(1)

Call 5: printNTo1(1)
        Print 1
        Call printNTo1(0)

Call 6: printNTo1(0)
        Base Case reached.
        Return.

Output:
5 4 3 2 1

Time Complexity:
O(N)
There are N effective recursive calls.

Auxiliary Space Complexity:
O(N)
There are N active recursive function calls
in the maximum call stack.

Important Observations:
1. Work happens before the recursive call.
2. Output is generated during the downward journey.
3. Each call reduces n by 1.
4. The base case prevents infinite recursion.
5. This is linear recursion because each call
   makes exactly one recursive call.
*/
