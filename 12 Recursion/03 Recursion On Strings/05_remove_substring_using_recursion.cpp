
/*
Question:
Remove all occurrences of a given substring
from a string using recursion.

Input:
s    = "daabcbaabcbc"
part = "abc"

Output:
"dab"

Approach:
1. Start from index 0.
2. If index == string size, stop.
3. Append the current character to result.
4. Check whether result ends with the given substring.
5. If a match is found, remove that suffix.
6. Recursively process the next input character.
7. At the end, result contains the final string.
*/

#include <iostream>
#include <string>
using namespace std;

// Removes all occurrences of part recursively.
void removeSubstring(const string &s, const string &part, int index, string &result)
{
    // Base Case:
    // All input characters have been processed.
    if (index == s.size())
    {
        return;
    }

    // Current Character Processing:
    // Append the current character to result.
    result.push_back(s[index]);

    // Check whether result ends with the given substring.
    if (result.size() >= part.size() && result.compare(result.size() - part.size(), part.size(), part) == 0)
    {
        // Remove the matching substring from the end.
        result.resize(result.size() - part.size());
    }

    // Recursive Call:
    // Process the next input character.
    removeSubstring(s, part, index + 1, result);
}

int main()
{
    string s = "daabcbaabcbc";
    string part = "abc";

    string result = "";

    if (part.empty())
    {
        cout << "Substring to remove cannot be empty."
             << endl;
        return 0;
    }

    // Initial Recursive Call:
    removeSubstring(s, part, 0, result);

    cout << "Original String: " << s << endl;
    cout << "Substring to Remove: " << part << endl;
    cout << "Result: " << result << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
Single Recursive Call
Index as State
Mutable Output
Suffix Matching
Substring Detection
Conditional Removal
Pre-recursion Processing
Void Recursion

Dry Run:

String:
"daabcbaabcbc"

Substring:
"abc"

Initial State:
index = 0
result = ""

Downward Journey:

removeSubstring(0)
    Append 'd'
    Result: "d"
    No suffix match.
    Call removeSubstring(1)

removeSubstring(1)
    Append 'a'
    Result: "da"
    No suffix match.
    Call removeSubstring(2)

removeSubstring(2)
    Append 'a'
    Result: "daa"
    No suffix match.
    Call removeSubstring(3)

removeSubstring(3)
    Append 'b'
    Result: "daab"
    No suffix match.
    Call removeSubstring(4)

removeSubstring(4)
    Append 'c'
    Result: "daabc"
    Suffix "abc" found.
    Remove "abc".

    Result: "da"
    Call removeSubstring(5)

removeSubstring(5)
    Append 'b'
    Result: "dab"
    No suffix match.
    Call removeSubstring(6)

removeSubstring(6)
    Append 'a'
    Result: "daba"
    No suffix match.
    Call removeSubstring(7)

removeSubstring(7)
    Append 'a'
    Result: "dabaa"
    No suffix match.
    Call removeSubstring(8)

removeSubstring(8)
    Append 'b'
    Result: "dabaab"
    No suffix match.
    Call removeSubstring(9)

removeSubstring(9)
    Append 'c'
    Result: "dabaabc"
    Suffix "abc" found.
    Remove "abc".

    Result: "daba"
    Call removeSubstring(10)

removeSubstring(10)
    Append 'b'
    Result: "dabab"
    No suffix match.
    Call removeSubstring(11)

removeSubstring(11)
    Append 'c'
    Result: "dababc"
    Suffix "abc" found.
    Remove "abc".

    Result: "dab"
    Call removeSubstring(12)

removeSubstring(12)
    Base Case: index == s.size()
    Return.

Output:
"dab"

Return Journey:

removeSubstring(12) -> Return
removeSubstring(11) -> Return
removeSubstring(10) -> Return
removeSubstring(9)  -> Return
removeSubstring(8)  -> Return
removeSubstring(7)  -> Return
removeSubstring(6)  -> Return
removeSubstring(5)  -> Return
removeSubstring(4)  -> Return
removeSubstring(3)  -> Return
removeSubstring(2)  -> Return
removeSubstring(1)  -> Return
removeSubstring(0)  -> Return

Time Complexity:
O(N * M)

N = length of input string.
M = length of substring to remove.

For each input character:
1. One character is appended.
2. Suffix comparison can take O(M).
3. Removing the suffix can take O(M).

Therefore, the conservative worst-case
time complexity is O(N * M).

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is N + 1,
which is O(N).

Output String Space:
O(N) in the worst case.

Total Additional Space:
O(N), including result and recursion stack.

Important:
1. Index is the recursive state.
2. Every input character is processed once.
3. The result string behaves like a stack.
4. Current character is appended before checking.
5. Only the suffix needs to be checked.
6. A matching suffix is removed using resize().
7. Removing a substring can expose another match
   as more input characters are processed.
8. The original input string is not modified.
9. The input string is passed by const reference.
10. The result string is passed by mutable reference.
11. Empty part is rejected by the driver.
12. If part does not occur, the original string
    remains unchanged in result.
13. C++ does not guarantee tail-call optimization.
*/
