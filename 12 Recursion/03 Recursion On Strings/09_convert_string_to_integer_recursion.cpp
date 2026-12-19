
/*
Question:
Convert a numeric string into an integer using recursion.

Do not use stoi() or atoi().

Input:
s = "-314"

Output:
-314

Input Rules:
1. Optional '+' or '-' sign is allowed.
2. At least one digit must be present.
3. Only decimal digits are allowed after the sign.
4. Result must fit within the int range.

Approach:
1. Identify the sign.
2. Set the maximum allowed absolute value.
3. Process digits recursively from left to right.
4. Convert each character into a numeric digit.
5. Update result = result * 10 + digit.
6. Check overflow before updating.
7. Apply the sign after successful conversion.
*/

#include <iostream>
#include <string>
#include <cctype>
#include <climits>
using namespace std;

// Recursively processes digits and builds the number.
bool parseDigits(const string &s, int index, long long limit, long long &result)
{
    // Base Case:
    // All digits have been processed successfully.
    if (index == s.size())
    {
        return true;
    }

    // Validate the current character.
    unsigned char ch = static_cast<unsigned char>(s[index]);

    if (!isdigit(ch))
    {
        return false;
    }

    // Convert character digit into integer digit.
    int digit = s[index] - '0';

    // Overflow Check:
    // Check before performing result * 10 + digit.
    if (result > (limit - digit) / 10)
    {
        return false;
    }

    // Accumulator Update:
    result = result * 10 + digit;

    // Recursive Call:
    // Process the next digit.
    return parseDigits(s, index + 1, limit, result);
}

// Converts a numeric string into an integer.
bool stringToInt(const string &s, int &answer)
{
    // Empty string is invalid.
    if (s.empty())
    {
        return false;
    }

    int index = 0;
    int sign = 1;

    // Identify the optional sign.
    if (s[index] == '-')
    {
        sign = -1;
        index++;
    }
    else if (s[index] == '+')
    {
        index++;
    }

    // At least one digit must follow the sign.
    if (index == s.size())
    {
        return false;
    }

    // Calculate the maximum allowed magnitude.
    long long limit = (sign == -1) ? -(static_cast<long long>(INT_MIN)) : INT_MAX;

    long long result = 0;

    // Start recursive digit processing.
    bool success = parseDigits(s, index, limit, result);

    if (!success)
    {
        return false;
    }

    // Apply the sign after successful conversion.
    answer = static_cast<int>(sign * result);

    return true;
}

int main()
{
    string s = "-314";

    int answer = 0;

    if (stringToInt(s, answer))
    {
        cout << "Original String: " << s << endl;
        cout << "Converted Integer: " << answer << endl;
    }
    else
    {
        cout << "Invalid input or integer overflow." << endl;
    }

    return 0;
}

/*
Pattern Used:
Linear Recursion
Forward Traversal
Digit Processing
Accumulator Pattern
Mutable State through Reference
Overflow Validation

Dry Run:

s = "-314"

Sign:
sign = -1
Starting index = 1
result = 0

Digit 3:
result = 0 * 10 + 3
result = 3

Digit 1:
result = 3 * 10 + 1
result = 31

Digit 4:
result = 31 * 10 + 4
result = 314

Base Case:
All digits processed.
Return true.

Final Result:
-1 * 314 = -314

Call Flow:
parseDigits(1)
    parseDigits(2)
        parseDigits(3)
            parseDigits(4)
                return true

Return Journey:
Every successful recursive call returns true.

Time Complexity:
O(n)
Each digit is processed exactly once.

Auxiliary Space Complexity:
O(n)
Maximum recursive call-stack depth is O(n).

Important Observations:
1. Character digit conversion uses ch - '0'.
2. The accumulator stores the partial integer.
3. The accumulator is passed by reference.
4. Sign is handled separately from digit processing.
5. Overflow is checked before multiplication and addition.
6. Invalid characters are rejected.
7. Long long safely handles the magnitude of INT_MIN.
8. This is a strict educational parser, not a complete
   implementation of every platform's atoi() behavior.
*/
