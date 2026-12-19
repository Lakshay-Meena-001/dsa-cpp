
/*
Question:
Find the Nth Fibonacci number using recursion.

Input:
N = 6

Output:
8

Fibonacci Sequence:
0 1 1 2 3 5 8

Approach:
1. If n == 0, return 0.
2. If n == 1, return 1.
3. Calculate fibonacci(n - 1).
4. Calculate fibonacci(n - 2).
5. Return the sum of both results.
*/

#include <iostream>
using namespace std;

// Calculates the Nth Fibonacci number recursively.
long long fibonacci(int n)
{
    // Base Case 1:
    if (n == 0)
    {
        return 0;
    }

    // Base Case 2:
    if (n == 1)
    {
        return 1;
    }

    // First Recursive Call:
    long long first = fibonacci(n - 1);

    // Second Recursive Call:
    long long second = fibonacci(n - 2);

    // Return Value Propagation:
    return first + second;
}

int main()
{
    int n = 6;

    if (n < 0)
    {
        cout << "Enter a non-negative number." << endl;
    }
    else
    {
        cout << "Fibonacci Number: " << fibonacci(n) << endl;
    }

    return 0;
}

/*
Pattern Used:
Tree Recursion
Two Recursive Calls
Return Value Propagation
Repeated Subproblems

Dry Run:

fibonacci(4)

fibonacci(4)
    = fibonacci(3) + fibonacci(2)

fibonacci(3)
    = fibonacci(2) + fibonacci(1)

fibonacci(2)
    = fibonacci(1) + fibonacci(0)

Base Cases:
fibonacci(0) = 0
fibonacci(1) = 1

Return Journey:

fibonacci(2) = 1 + 0 = 1
fibonacci(3) = 1 + 1 = 2
fibonacci(4) = 2 + 1 = 3

Time Complexity:
O(2^N) as a simple upper bound.
The exact number of calls follows the Fibonacci recurrence.

Auxiliary Space Complexity:
O(N)
Maximum recursive call-stack depth is O(N).

Important:
1. Fibonacci makes two recursive calls.
2. The recursion structure forms a tree.
3. The same subproblems are calculated repeatedly.
4. The maximum stack depth is linear, not exponential.
5. Naive recursion is inefficient for large N.
6. long long eventually overflows.
*/
