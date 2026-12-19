
/*
Question:
Calculate the sum of natural numbers from 1 to N
using recursion.

Input:
N = 5

Output:
15

Approach:
1. Check the base case.
2. Calculate sum of n - 1 recursively.
3. Add the current n to the returned result.
4. Return the final sum.
*/

#include <iostream>
using namespace std;

// Calculates the sum of natural numbers from 1 to N.
long long sumOfN(int n)
{
    // Base Case:
    // Sum of zero natural numbers is 0.
    if (n == 0)
    {
        return 0;
    }

    // Return Value Propagation:
    // Add the current number to the sum of smaller numbers.
    return n + sumOfN(n - 1);
}

int main()
{
    int n = 5;

    if (n < 0)
    {
        cout << "Enter a non-negative number." << endl;
    }
    else
    {
        cout << "Sum: " << sumOfN(n) << endl;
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

sumOfN(5)
    return 5 + sumOfN(4)

sumOfN(4)
    return 4 + sumOfN(3)

sumOfN(3)
    return 3 + sumOfN(2)

sumOfN(2)
    return 2 + sumOfN(1)

sumOfN(1)
    return 1 + sumOfN(0)

sumOfN(0)
    return 0

Unwinding / Return Journey:

sumOfN(0) = 0
sumOfN(1) = 1 + 0  = 1
sumOfN(2) = 2 + 1  = 3
sumOfN(3) = 3 + 3  = 6
sumOfN(4) = 4 + 6  = 10
sumOfN(5) = 5 + 10 = 15

Final Answer:
15

Time Complexity:
O(N)
There are N + 1 function calls, including the base case.

Auxiliary Space Complexity:
O(N)
Maximum recursive call-stack depth is N + 1.

Important:
1. Base case returns 0 because adding zero changes nothing.
2. Each call waits for the smaller sum.
3. Addition happens during the return journey.
4. This is return value propagation.
*/
