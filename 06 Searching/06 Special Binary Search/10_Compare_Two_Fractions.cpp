
/*
Question:
Compare two fractions and determine which one is greater
or whether both are equal.

Input:
Fraction 1 = 1/2
Fraction 2 = 2/3

Output:
2/3 is greater

Approach:
Use cross multiplication:
First numerator * Second denominator
Second numerator * First denominator

Compare both products.
*/

#include <iostream>
using namespace std;

int compareFractions(int num1, int den1, int num2, int den2)
{
    long long left = 1LL * num1 * den2;
    long long right = 1LL * num2 * den1;

    if (left < right)
    {
        return -1;
    }

    if (left > right)
    {
        return 1;
    }

    return 0;
}

int main()
{
    int num1 = 1, den1 = 2;
    int num2 = 2, den2 = 3;

    int result = compareFractions(num1, den1, num2, den2);

    if (result == -1)
        cout << "First fraction is smaller";
    else if (result == 1)
        cout << "First fraction is greater";
    else
        cout << "Both fractions are equal";

    return 0;
}

/*
Pattern Used:
Rational Number Comparison / Cross Multiplication.

Step-by-Step Algorithm:
1. Multiply num1 * den2.
2. Multiply num2 * den1.
3. Compare both products.
4. Return -1 if first is smaller.
5. Return 1 if first is greater.
6. Return 0 if both are equal.

Dry Run:
Fraction 1 = 1/2
Fraction 2 = 2/3

left = 1 * 3 = 3
right = 2 * 2 = 4

3 < 4
First fraction is smaller.

Time Complexity: O(1)
Space Complexity: O(1)

Important:
- Denominators must be positive and non-zero.
- 1LL promotes multiplication to long long.
- For larger integer types, even long long can overflow.
- Equivalent fractions return 0.

Learning:
Fractions can be compared without decimal conversion.
Cross multiplication allows direct integer comparison.
*/
