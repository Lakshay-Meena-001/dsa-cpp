/*
Question:
Generate all subsequences of a string using recursion.

Input:
str = "abc"

Output:
abc
ab
ac
a
bc
b
c
""

Approach:
1. Start from index 0 with an empty current string.
2. If index == string size, store current.
3. Include the current character.
4. Recursively process the next character.
5. Remove the included character using pop_back().
6. Exclude the current character.
7. Recursively process the next character.
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Generates all subsequences of a string.
void generateSubsequences(const string &str, int index, string &current, vector<string> &result)
{
    // Base Case:
    // All characters have been considered.
    if (index == str.size())
    {
        result.push_back(current);
        return;
    }

    // Include Choice:
    // Include the current character.
    current.push_back(str[index]);

    // Recursive Call:
    // Process the next character.
    generateSubsequences(str, index + 1, current, result);

    // Backtracking:
    // Remove the current character.
    current.pop_back();

    // Exclude Choice:
    // Skip the current character.
    generateSubsequences(str, index + 1, current, result);
}

int main()
{
    string str = "abc";

    string current;
    vector<string> result;

    // Initial Recursive Call:
    generateSubsequences(str, 0, current, result);

    cout << "All Subsequences:" << endl;

    for (const string &subsequence : result)
    {
        if (subsequence.empty())
        {
            cout << "\"\"" << endl;
        }
        else
        {
            cout << subsequence << endl;
        }
    }

    return 0;
}

/*
Pattern Used:
Include / Exclude Recursion
Two Recursive Choices
Decision Tree
Index as State
Backtracking
Result Collection at Base Case

Dry Run:

String:
"abc"

Initial Call:
generateSubsequences(0, "")

Downward Journey:

generateSubsequences(0, "")
    Include 'a'
    current = "a"

    generateSubsequences(1, "a")
        Include 'b'
        current = "ab"

        generateSubsequences(2, "ab")
            Include 'c'
            current = "abc"

            generateSubsequences(3, "abc")
                Base Case
                Store "abc"

            Exclude 'c'
            Store "ab"

        Backtrack: Remove 'b'

        Exclude 'b'
        current = "a"

        Include 'c'
        Store "ac"

        Exclude 'c'
        Store "a"

    Backtrack: Remove 'a'

    Exclude 'a'
        Explore remaining characters.

Remaining subsequences:
"bc"
"b"
"c"
""

Return Journey:

Every recursive call returns after exploring
both Include and Exclude choices.

Time Complexity:
O(N * 2^N)

There are 2^N subsequences.
Copying each subsequence into result takes up to O(N).

Auxiliary Space Complexity:
O(N)

Recursion depth is O(N).
Current string requires at most O(N) space.

Output Space Complexity:
O(N * 2^N)

Important Observations:

1. Every character has two choices.
2. The original character order is preserved.
3. The index represents the current character.
4. The base case stores one completed subsequence.
5. Empty string is also a valid subsequence.
6. push_back() performs Include.
7. pop_back() restores the previous state.
8. The same recursion pattern works for arrays
   and strings because the decisions are identical.
*/