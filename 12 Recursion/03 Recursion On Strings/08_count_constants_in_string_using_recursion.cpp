
/*
Question:
Count the total number of consonants in a string using recursion.

Input:
s = "hello"

Output:
3

Approach:
1. Start traversing the string from index 0.
2. Check whether the current character is a consonant.
3. If it is a consonant, contribute 1.
4. Otherwise, contribute 0.
5. Recursively count consonants from the next index.
6. Return the sum of the current contribution and remaining count.
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Checks whether a character is a consonant.
bool isConsonant(char ch)
{
    // Convert the character to lowercase safely.
    unsigned char value = static_cast<unsigned char>(ch);

    char lower = static_cast<char>(tolower(value));

    // Ignore spaces, digits and special characters.
    if (!isalpha(static_cast<unsigned char>(lower)))
    {
        return false;
    }

    // A consonant is an alphabetic character that is not a vowel.
    return lower != 'a' && lower != 'e' && lower != 'i' && lower != 'o' && lower != 'u';
}

// Counts consonants using recursion.
int countConsonants(const string &s, int index)
{
    // Base Case:
    // All characters have been processed.
    if (index == s.size())
    {
        return 0;
    }

    // Current Character Contribution:
    // 1 if consonant, otherwise 0.
    int current = isConsonant(s[index]) ? 1 : 0;

    // Recursive Call:
    // Count consonants in the remaining string.
    int remaining = countConsonants(s, index + 1);

    // Return Value Propagation:
    return current + remaining;
}

int main()
{
    string s = "hello";

    int result = countConsonants(s, 0);

    cout << "String: " << s << endl;
    cout << "Total consonants: " << result << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
Forward Traversal
Conditional Counting
Return Value Propagation

Dry Run:

s = "hello"

index 0: h -> consonant -> 1
index 1: e -> vowel     -> 0
index 2: l -> consonant -> 1
index 3: l -> consonant -> 1
index 4: o -> vowel     -> 0
index 5: Base Case      -> 0

Call Flow:
0 -> 1 -> 2 -> 3 -> 4 -> 5

Return Journey:
index 5 = 0
index 4 = 0 + 0 = 0
index 3 = 1 + 0 = 1
index 2 = 1 + 1 = 2
index 1 = 0 + 2 = 2
index 0 = 1 + 2 = 3

Time Complexity:
O(n)
Every character is checked exactly once.

Auxiliary Space Complexity:
O(n)
Maximum recursive call-stack depth is O(n).

Important Observations:
1. Every character contributes either 1 or 0.
2. Spaces, digits and punctuation are ignored.
3. Uppercase and lowercase letters are both handled.
4. The original string is not modified.
5. The string is passed by const reference.
6. C++ does not guarantee tail-call optimization.
*/
