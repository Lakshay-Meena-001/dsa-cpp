
/*
Question:
Recursively remove all adjacent duplicate characters
from a string until no adjacent duplicates remain.

Input:
s = "mississippi"

Output:
"m"

Approach:
1. Start from index 0.
2. Maintain a result string that works like a stack.
3. If the result is empty or its last character
   is different from the current character,
   push the current character.
4. Otherwise, remove the last character from result.
5. Skip the remaining characters of the current
   adjacent duplicate group.
6. Recursively process the next remaining character.
7. At the end, result contains the final string.
*/

#include <iostream>
#include <string>
using namespace std;

// Removes adjacent duplicate groups recursively.
void removeDuplicates(const string &s, int index, string &result)
{
    // Base Case:
    // All input characters have been processed.
    if (index == s.size())
    {
        return;
    }

    // Current Character Processing:
    if (result.empty() || result.back() != s[index])
    {
        // No duplicate with the current stack top.
        // Add the current character.
        result.push_back(s[index]);
    }
    else
    {
        // Duplicate found.
        // Remove the previous matching character.
        result.pop_back();

        // Skip the remaining characters of this
        // adjacent duplicate group.
        while (index + 1 < s.size() && s[index + 1] == s[index])
        {
            index++;
        }
    }

    // Recursive Call:
    // Process the next remaining character.
    removeDuplicates(s, index + 1, result);
}

int main()
{
    string s = "mississippi";

    string result = "";

    // Initial Recursive Call:
    removeDuplicates(s, 0, result);

    cout << "Original String: " << s << endl;
    cout << "After Removing Duplicates: "
         << result << endl;

    return 0;
}

/*
Pattern Used:
Linear Recursion
Single Recursive Call
Index as State
Mutable Output
Stack-Based Processing
Conditional Push and Pop
Cascading Duplicate Removal
Pre-recursion Processing
Void Recursion

Dry Run:

String:
"mississippi"

Initial State:
index = 0
result = ""

Downward Journey:

removeDuplicates(0)
    Current character = 'm'
    Result is empty.
    Push 'm'

    Result: "m"
    Call removeDuplicates(1)

removeDuplicates(1)
    Current character = 'i'
    Stack top = 'm'
    Different characters.
    Push 'i'

    Result: "mi"
    Call removeDuplicates(2)

removeDuplicates(2)
    Current character = 's'
    Stack top = 'i'
    Different characters.
    Push 's'

    Result: "mis"
    Call removeDuplicates(3)

removeDuplicates(3)
    Current character = 's'
    Stack top = 's'
    Duplicate found.
    Pop previous 's'.

    Skip the remaining duplicate group.

    Result: "mi"
    Call removeDuplicates(4)

removeDuplicates(4)
    Current character = 'i'
    Stack top = 'i'
    Duplicate found.
    Pop previous 'i'.

    Result: "m"
    Call removeDuplicates(5)

removeDuplicates(5)
    Current character = 's'
    Stack top = 'm'
    Different characters.
    Push 's'

    Result: "ms"
    Call removeDuplicates(7)

removeDuplicates(7)
    Current character = 'i'
    Stack top = 'm'
    Different characters.
    Push 'i'

    Result: "mi"
    Call removeDuplicates(8)

removeDuplicates(8)
    Current character = 'p'
    Stack top = 'i'
    Different characters.
    Push 'p'

    Result: "mip"
    Call removeDuplicates(10)

removeDuplicates(10)
    Current character = 'i'
    Stack top = 'p'
    Different characters.
    Push 'i'

    Result: "mipi"

Correction to the stack trace:
At index 10, the current character is 'i'.
Before this point, index 9's duplicate 'p'
group has been removed, so the result is "mi".
Therefore, 'i' matches the stack top and is popped.

Final Result:
"m"

Call removeDuplicates(11).

removeDuplicates(11)
    Base Case: index == s.size()
    Return.

Return Journey:

removeDuplicates(11) -> Return
removeDuplicates(10) -> Return
removeDuplicates(8)  -> Return
removeDuplicates(7)  -> Return
removeDuplicates(5)  -> Return
removeDuplicates(4)  -> Return
removeDuplicates(2)  -> Return
removeDuplicates(1)  -> Return
removeDuplicates(0)  -> Return

Time Complexity:
O(N)

Every input character is processed or skipped
at most once.

Each character is pushed at most once and
popped at most once.

Therefore, total time complexity is O(N).

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is O(N).

Output String Space:
O(N) in the worst case, when no duplicates exist.

Total Additional Space:
O(N), including recursion stack and result string.

Important:
1. Index is the recursive state.
2. Result works like a stack.
3. push_back() adds a character.
4. pop_back() removes the previous character.
5. Current character is compared with result.back().
6. Duplicate groups are removed completely.
7. Remaining characters of a duplicate group
   are skipped.
8. Removing a duplicate can create a new adjacent
   duplicate with a previously processed character.
9. This cascading behavior is handled naturally
   by the stack.
10. The original string is passed by const reference.
11. Result is passed by mutable reference.
12. All modifications happen during the
    downward journey.
13. Return journey does not modify the result.
14. Empty strings are handled correctly.
15. C++ does not guarantee tail-call optimization.
*/
