
/*
Question:
Calculate the factorial of a non-negative integer N
using recursion.

Input:
N = 5

Output:
120

Approach:
1. Check the base case.
2. Calculate factorial of n - 1 recursively.
3. Multiply the returned result by n.
4. Return the final answer.
*/

#include <iostream>
using namespace std;

// Calculates factorial using recursion.
long long factorial(int n)
{
    // Base Case:
    // Factorial of 0 is 1.
    if (n == 0)
    {
        return 1;
    }

    // Recursive Call + Return Value Propagation:
    // Calculate factorial of the smaller problem
    // and multiply it by the current number.
    return n * factorial(n - 1);
}

int main()
{
    int n = 5;

    if (n < 0)
    {
        cout << "Factorial is not defined for negative numbers." << endl;
    }
    else
    {
        cout << "Factorial: " << factorial(n) << endl;
    }

    return 0;
}

/*
Pattern Used:
Linear Recursion
One Recursive Call
Return Value Propagation
Recursive Call -> Work
Head Recursion

Dry Run:

factorial(5)
    return 5 * factorial(4)

factorial(4)
    return 4 * factorial(3)

factorial(3)
    return 3 * factorial(2)

factorial(2)
    return 2 * factorial(1)

factorial(1)
    return 1 * factorial(0)

factorial(0)
    return 1

Unwinding / Return Journey:

factorial(0) = 1
factorial(1) = 1 * 1  = 1
factorial(2) = 2 * 1  = 2
factorial(3) = 3 * 2  = 6
factorial(4) = 4 * 6  = 24
factorial(5) = 5 * 24 = 120

Final Answer:
120

Time Complexity:
O(N)
There are N + 1 function calls, including the base case.

Auxiliary Space Complexity:
O(N)
The maximum recursive call-stack depth is N + 1.

Important:
1. Base case returns 1, not 0.
2. Each call waits for the smaller factorial result.
3. Multiplication happens during the return journey.
4. This is return value propagation.
5. long long supports larger values than int,
   but factorial still overflows for sufficiently large N.
*/
