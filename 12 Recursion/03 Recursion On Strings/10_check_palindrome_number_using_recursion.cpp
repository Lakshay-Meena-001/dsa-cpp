
/*
Question:
Check whether a given integer is a palindrome using recursion.

Input:
n = 12321

Output:
Number is a palindrome.

Approach:
1. Reject negative numbers.
2. Reverse the number using recursion.
3. Extract the last digit using n % 10.
4. Append the extracted digit to the reversed number.
5. Remove the last digit using n / 10.
6. Compare the reversed number with the original number.
*/

#include <iostream>
using namespace std;

// Reverses a number using recursion.
long long reverseNumber(long long n, long long reversed)
{
    // Base Case:
    // All digits have been processed.
    if (n == 0)
    {
        return reversed;
    }

    // Extract the last digit.
    int digit = n % 10;

    // Add the digit to the reversed number.
    reversed = reversed * 10 + digit;

    // Recursive Call:
    // Remove the last digit and continue.
    return reverseNumber(n / 10, reversed);
}

// Checks whether a number is a palindrome.
bool isPalindrome(int n)
{
    // Negative numbers are not considered palindromes.
    if (n < 0)
    {
        return false;
    }

    // Reverse the original number.
    long long reversed = reverseNumber(n, 0);

    // Compare original and reversed numbers.
    return static_cast<long long>(n) == reversed;
}

int main()
{
    int n = 12321;

    if (isPalindrome(n))
    {
        cout << n << " is a palindrome." << endl;
    }
    else
    {
        cout << n << " is not a palindrome." << endl;
    }

    return 0;
}

/*
Pattern Used:
Linear Recursion
Digit Extraction
Accumulator Pattern
Mathematical Processing
Boolean Decision

Dry Run:

n = 12321

reverseNumber(12321, 0)
    digit = 1
    reversed = 1

    reverseNumber(1232, 1)
        digit = 2
        reversed = 12

        reverseNumber(123, 12)
            digit = 3
            reversed = 123

            reverseNumber(12, 123)
                digit = 2
                reversed = 1232

                reverseNumber(1, 1232)
                    digit = 1
                    reversed = 12321

                    reverseNumber(0, 12321)
                        return 12321

Final Comparison:

Original = 12321
Reversed = 12321

Result = true

Call Flow:
12321 -> 1232 -> 123 -> 12 -> 1 -> 0

Return Journey:
The base case returns the final accumulator.
Each previous call propagates that value unchanged.

Time Complexity:
O(d)
Where d is the number of digits.

Auxiliary Space Complexity:
O(d)
The recursion stack contains O(d) active calls.

Important Observations:
1. Modulo 10 extracts the last digit.
2. Division by 10 removes the last digit.
3. The accumulator constructs the reversed number.
4. Negative numbers are rejected.
5. long long safely stores the reversed value of
   every non-negative int input.
6. Zero is correctly treated as a palindrome.
7. C++ does not guarantee tail-call optimization.
*/
