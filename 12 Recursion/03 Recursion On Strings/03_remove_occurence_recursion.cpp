
/*
Question:
Remove all occurrences of a given character
from a string using recursion.

Input:
s = "banana"
target = 'a'

Output:
"bnn"

Approach:
1. Start from index 0.
2. If index == string size, stop.
3. Check the current character.
4. If current character is not equal to target,
   append it to the result string.
5. If current character equals target, skip it.
6. Recursively process the next index.
*/

#include <iostream>
#include <string>
using namespace std;

// Removes all occurrences of target recursively.
void removeCharacter(const string &s, char target, int index, string &result)
{
    // Base Case:
    // All characters have been processed.
    if (index == s.size())
    {
        return;
    }

    // Current Character Processing:
    // Keep only characters that are not equal to target.
    if (s[index] != target)
    {
        result.push_back(s[index]);
    }

    // Recursive Call:
    // Process the remaining string.
    removeCharacter(s, target, index + 1, result);
}

int main()
{
    string s = "banana";
    char target = 'a';

    string result = "";

    // Initial Recursive Call:
    removeCharacter(s, target, 0, result);

    cout << "Original String: " << s << endl;
    cout << "Target Character: " << target << endl;
    cout << "Result: " << result << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
Single Recursive Call
Index as State
Conditional Processing
Mutable Output
Pre-recursion Processing
Void Recursion

Dry Run:

String:
"banana"

Target:
'a'

Initial Call:
removeCharacter(s, 'a', 0, result)

Initial Result:
""

Downward Journey:

removeCharacter(0)
    Current character = 'b'
    'b' != 'a'
    Append 'b'

    Result: "b"

    Call removeCharacter(1)

removeCharacter(1)
    Current character = 'a'
    'a' == 'a'
    Skip character

    Result: "b"

    Call removeCharacter(2)

removeCharacter(2)
    Current character = 'n'
    'n' != 'a'
    Append 'n'

    Result: "bn"

    Call removeCharacter(3)

removeCharacter(3)
    Current character = 'a'
    'a' == 'a'
    Skip character

    Result: "bn"

    Call removeCharacter(4)

removeCharacter(4)
    Current character = 'n'
    'n' != 'a'
    Append 'n'

    Result: "bnn"

    Call removeCharacter(5)

removeCharacter(5)
    Current character = 'a'
    'a' == 'a'
    Skip character

    Result: "bnn"

    Call removeCharacter(6)

removeCharacter(6)
    Base Case: index == s.size()
    Return

Output:
"bnn"

Return Journey:

removeCharacter(6) -> Return
removeCharacter(5) -> Return
removeCharacter(4) -> Return
removeCharacter(3) -> Return
removeCharacter(2) -> Return
removeCharacter(1) -> Return
removeCharacter(0) -> Return

Time Complexity:
O(N)

Every character is visited exactly once.

Appending a character using push_back()
takes amortized O(1) time.

Therefore, total time complexity is O(N).

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is N + 1,
which is O(N).

Output String Space:
O(N) in the worst case, when no character
matches the target.

Important:
1. Index is the recursive state.
2. Every call processes one character.
3. index + 1 moves towards the base case.
4. Matching characters are skipped.
5. Non-matching characters are appended.
6. The same result string is shared by reference.
7. Original string is passed using const reference.
8. No string copy is created for recursive calls.
9. Result construction happens during the
   downward journey.
10. Return journey does not modify the result.
11. Empty strings are handled correctly.
12. If target does not occur, the result equals
    the original string.
13. If every character matches target,
    the result is an empty string.
14. C++ does not guarantee tail-call optimization.
*/
