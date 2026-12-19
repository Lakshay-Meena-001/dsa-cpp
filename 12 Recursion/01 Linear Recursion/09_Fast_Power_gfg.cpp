
/*
Question:
Calculate x raised to power n using recursive
Binary Exponentiation (Fast Power).

Input:
x = 2
n = 10

Output:
1024

Approach:
1. Check the base case.
2. Recursively calculate power for n / 2.
3. Store the result in half.
4. If n is even, return half * half.
5. If n is odd, return x * half * half.

Assumption:
n is a non-negative integer.
*/

#include <iostream>
using namespace std;

// Calculates x raised to power n in O(log N) time.
long long fastPower(long long x, int n)
{
    // Base Case:
    // Any number raised to power 0 is 1.
    if (n == 0)
    {
        return 1;
    }

    // Recursive Call:
    // Reduce the exponent by half.
    long long half = fastPower(x, n / 2);

    // If exponent is even:
    // x^n = x^(n/2) * x^(n/2)
    if (n % 2 == 0)
    {
        return half * half;
    }

    // If exponent is odd:
    // x^n = x * x^(n/2) * x^(n/2)
    return x * half * half;
}

int main()
{
    long long x = 2;
    int n = 10;

    if (n < 0)
    {
        cout << "This implementation supports non-negative exponents."
             << endl;
    }
    else
    {
        cout << "Fast Power: " << fastPower(x, n) << endl;
    }

    return 0;
}

/*
Pattern Used:
Binary Exponentiation
Divide Exponent by 2
Return Value Propagation
One Recursive Call

Dry Run:

x = 2, n = 10

fastPower(2, 10)
    half = fastPower(2, 5)

fastPower(2, 5)
    half = fastPower(2, 2)

fastPower(2, 2)
    half = fastPower(2, 1)

fastPower(2, 1)
    half = fastPower(2, 0)

fastPower(2, 0)
    return 1

Unwinding:

fastPower(2, 1)
    2 * 1 * 1 = 2

fastPower(2, 2)
    2 * 2 = 4

fastPower(2, 5)
    2 * 4 * 4 = 32

fastPower(2, 10)
    32 * 32 = 1024

Final Answer:
1024

Time Complexity:
O(log N)
The exponent is divided by 2 in every recursive call.

Auxiliary Space Complexity:
O(log N)
The maximum recursive call-stack depth is O(log N).

Important:
1. Store the recursive result in half.
2. Do not calculate the same recursive call twice.
3. Even exponent: half * half.
4. Odd exponent: x * half * half.
5. This implementation does not handle negative exponents.
6. long long can overflow for sufficiently large results.
*/
