
#include <iostream>
#include <string>
using namespace std;

class Solution
{
private:
    const string belowTwenty[20] =
        {
            "Zero", "One", "Two", "Three", "Four",
            "Five", "Six", "Seven", "Eight", "Nine",
            "Ten", "Eleven", "Twelve", "Thirteen",
            "Fourteen", "Fifteen", "Sixteen",
            "Seventeen", "Eighteen", "Nineteen"};

    const string tens[10] =
        {
            "", "", "Twenty", "Thirty", "Forty",
            "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};

    // Convert a non-negative number into English words.
    string convert(long long num)
    {
        // Internal zero remainder contributes no words.
        if (num == 0)
        {
            return "";
        }

        // Case 1: Numbers from 1 to 19.
        if (num < 20)
        {
            return belowTwenty[num];
        }

        // Case 2: Numbers from 20 to 99.
        if (num < 100)
        {
            string result = tens[num / 10];

            if (num % 10 != 0)
            {
                result += " " + convert(num % 10);
            }

            return result;
        }

        // Case 3: Numbers from 100 to 999.
        if (num < 1000)
        {
            string result =
                belowTwenty[num / 100] + " Hundred";

            if (num % 100 != 0)
            {
                result += " " + convert(num % 100);
            }

            return result;
        }

        // Case 4: Thousands.
        if (num < 1000000)
        {
            string result =
                convert(num / 1000) + " Thousand";

            if (num % 1000 != 0)
            {
                result += " " + convert(num % 1000);
            }

            return result;
        }

        // Case 5: Millions.
        if (num < 1000000000)
        {
            string result =
                convert(num / 1000000) + " Million";

            if (num % 1000000 != 0)
            {
                result += " " + convert(num % 1000000);
            }

            return result;
        }

        // Case 6: Billions.
        string result =
            convert(num / 1000000000) + " Billion";

        if (num % 1000000000 != 0)
        {
            result += " " + convert(num % 1000000000);
        }

        return result;
    }

public:
    string numberToWords(int num)
    {
        // Public input zero must return "Zero".
        if (num == 0)
        {
            return "Zero";
        }

        return convert(num);
    }
};

int main()
{
    Solution solution;

    int num;

    cout << "Enter a number: ";
    cin >> num;

    if (num < 0)
    {
        cout << "Negative numbers are not supported "
             << "by LeetCode 273.\n";
        return 0;
    }

    cout << solution.numberToWords(num) << '\n';

    return 0;
}

/*
THEORY: INTEGER TO ENGLISH WORDS (LC 273)

1. Problem:
   Convert a non-negative integer into English words.

2. Mathematical decomposition:
   Divide the number using place-value groups:
   Billion, Million, Thousand, and the final chunk.

3. Recursive contract:
   convert(num) returns the English representation
   of the given non-negative number.

4. Small-number conversion:
   0-19: Direct lookup.
   20-99: Tens + optional ones.
   100-999: Hundreds + optional remainder.

5. Recursive scale conversion:
   Thousands:
       convert(num / 1000) + Thousand
       + convert(num % 1000)

   Millions:
       convert(num / 1000000) + Million
       + convert(num % 1000000)

   Billions:
       convert(num / 1000000000) + Billion
       + convert(num % 1000000000)

6. Zero handling:
   Public input 0 returns "Zero".
   Internal zero remainder returns empty string.
   This prevents extra Zero words in the result.

7. Complexity:
   Time: O(log n) for the recursive decomposition,
         treating bounded-size word/string operations
         as constant work.
   Space: O(log n) recursion stack.

8. Core recursion lessons:
   - Mathematical decomposition.
   - Place-value representation.
   - Recursive faith.
   - Smaller subproblems.
   - Combining recursive results.
   - Handling zero and boundary cases.
*/
