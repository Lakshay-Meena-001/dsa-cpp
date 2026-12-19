
/*
Question:
Reverse a string using recursion.

Input:
s = "HELLO"

Output:
"OLLEH"

Approach:
1. Start with two pointers: left and right.
2. Initially, left = 0 and right = string size - 1.
3. If left >= right, stop recursion.
4. Swap the characters at left and right.
5. Recursively process the remaining substring
   by moving left forward and right backward.
*/

#include <iostream>
#include <string>
#include <utility>
using namespace std;

// Reverses a string recursively using two pointers.
void reverseString(string &s, int left, int right)
{
    // Base Case:
    // All character pairs have been processed.
    if (left >= right)
    {
        return;
    }

    // Current Processing:
    // Swap the characters at both ends.
    swap(s[left], s[right]);

    // Recursive Call:
    // Move both pointers towards the center.
    reverseString(s, left + 1, right - 1);
}

int main()
{
    string s = "HELLO";

    // Initial Recursive Call:
    reverseString(s, 0, static_cast<int>(s.size()) - 1);

    cout << "Reversed String: " << s << endl;

    return 0;
}

/*
Pattern Used:
Two Pointer Recursion
Single Recursive Call
Left-Right Pointer State
In-Place Modification
Pre-recursion Processing
Void Recursion

Dry Run:

String:
"HELLO"

Index:
 0 1 2 3 4
 H E L L O

Initial Call:
reverseString(s, 0, 4)

Downward Journey:

reverseString(0, 4)
    Swap s[0] and s[4]
    H <-> O

    String: OELLH

    Call reverseString(1, 3)

reverseString(1, 3)
    Swap s[1] and s[3]
    E <-> L

    String: OLLEH

    Call reverseString(2, 2)

reverseString(2, 2)
    Base Case: left >= right
    Return

Output:
OLLEH

Return Journey:

reverseString(2, 2) -> Return
reverseString(1, 3) -> Return
reverseString(0, 4) -> Return

Time Complexity:
O(N)

Approximately N/2 swaps are performed.
Each swap takes O(1) time.

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is
floor(N/2) + 1, which is O(N).

Important:
1. Left and right are the recursive states.
2. Initially, left = 0 and right = N - 1.
3. Each call swaps one pair of characters.
4. left + 1 moves the left pointer forward.
5. right - 1 moves the right pointer backward.
6. Recursion stops when left >= right.
7. Swapping happens before the recursive call.
8. Therefore, all modifications happen during
   the downward journey.
9. The original string is passed by reference
   to avoid copying.
10. The string is modified in-place.
11. No additional output string is created.
12. Empty and single-character strings are
    handled correctly.
13. Recursion uses additional call-stack memory.
14. C++ does not guarantee tail-call optimization.
*/
