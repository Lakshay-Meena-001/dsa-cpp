
/*
Question:
Print numbers from 1 to N using recursion.

Input:
N = 5

Output:
1 2 3 4 5

Approach:
1. Check the base case.
2. Make a recursive call with n - 1.
3. Print the current number after the recursive call.
*/

#include <iostream>
using namespace std;

// Prints numbers from 1 to N using recursion.
void print1ToN(int n)
{
    // Base Case:
    // Stop when n becomes 0 or negative.
    if (n <= 0)
    {
        return;
    }

    // Recursive Call:
    // First solve the smaller problem.
    print1ToN(n - 1);

    // Work:
    // Print the current number after the recursive call returns.
    cout << n << " ";
}

int main()
{
    int n = 5;

    print1ToN(n);

    cout << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
One Recursive Call
After-Call Work
Recursive Call -> Work
Head Recursion

Dry Run:

n = 5

Downward Journey:

print1ToN(5)
    print1ToN(4)
        print1ToN(3)
            print1ToN(2)
                print1ToN(1)
                    print1ToN(0)
                        Base Case -> Return

Unwinding Journey:

print1ToN(1) -> Print 1
print1ToN(2) -> Print 2
print1ToN(3) -> Print 3
print1ToN(4) -> Print 4
print1ToN(5) -> Print 5

Output:
1 2 3 4 5

Time Complexity:
O(N)
There are N effective recursive calls.

Auxiliary Space Complexity:
O(N)
Maximum N active recursive calls are stored
in the call stack.

Important Observations:
1. Recursive call happens before printing.
2. No output is generated during the downward journey.
3. Printing happens during the return/unwinding journey.
4. Each call reduces n by 1.
5. This is linear recursion because each call
   makes exactly one recursive call.
*/
