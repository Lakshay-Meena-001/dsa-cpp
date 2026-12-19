
/*
Question:
Calculate x raised to the power n using recursion.

Input:
x = 2
n = 5

Output:
32

Approach:
1. Check the base case.
2. Calculate power(x, n - 1) recursively.
3. Multiply the returned result by x.
4. Return the final answer.

Assumption:
n is a non-negative integer.
*/

#include <iostream>
using namespace std;

// Calculates x raised to the power n.
long long power(int x, int n)
{
    // Base Case:
    // Any non-zero number raised to power 0 is 1.
    if (n == 0)
    {
        return 1;
    }

    // Return Value Propagation:
    // Multiply x by the result of the smaller problem.
    return x * power(x, n - 1);
}

int main()
{
    int x = 2;
    int n = 5;

    if (n < 0)
    {
        cout << "This implementation supports non-negative exponents." << endl;
    }
    else
    {
        cout << "Power: " << power(x, n) << endl;
    }

    return 0;
}

/*
Pattern Used:
Linear Recursion
One Recursive Call
Return Value Propagation
Recursive Call -> Work

Dry Run:

power(2, 5)
    return 2 * power(2, 4)

power(2, 4)
    return 2 * power(2, 3)

power(2, 3)
    return 2 * power(2, 2)

power(2, 2)
    return 2 * power(2, 1)

power(2, 1)
    return 2 * power(2, 0)

power(2, 0)
    return 1

Unwinding / Return Journey:

power(2, 0) = 1
power(2, 1) = 2 * 1  = 2
power(2, 2) = 2 * 2  = 4
power(2, 3) = 2 * 4  = 8
power(2, 4) = 2 * 8  = 16
power(2, 5) = 2 * 16 = 32

Final Answer:
32

Time Complexity:
O(N)
There are N + 1 function calls.

Auxiliary Space Complexity:
O(N)
Maximum recursive call-stack depth is N + 1.

Important:
1. Base case returns 1, not 0.
2. Each call decreases the exponent by 1.
3. Multiplication happens during the return journey.
4. This is linear recursion.
5. This implementation does not handle negative exponents.
6. long long can overflow for sufficiently large results.
*/
