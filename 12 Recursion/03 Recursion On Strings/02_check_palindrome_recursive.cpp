
/*
Question:
Check whether a string is a palindrome using recursion.

Input:
s = "MADAM"

Output:
Palindrome

Approach:
1. Start with two pointers: left and right.
2. Initially, left = 0 and right = string size - 1.
3. If left >= right, all character pairs match.
   Return true.
4. If characters at left and right are different,
   return false.
5. If both characters match, recursively check
   the remaining substring.
6. Move left forward and right backward.
*/

#include <iostream>
#include <string>
using namespace std;

// Checks whether a string is a palindrome recursively.
bool isPalindrome(const string &s, int left, int right)
{
    // Base Case 1:
    // All required character pairs have been checked.
    if (left >= right)
    {
        return true;
    }

    // Base Case 2:
    // Mismatching characters mean the string
    // cannot be a palindrome.
    if (s[left] != s[right])
    {
        return false;
    }

    // Recursive Call:
    // Check the remaining inner substring.
    return isPalindrome(s, left + 1, right - 1);
}

int main()
{
    string s = "MADAM";

    // Initial Recursive Call:
    bool result = isPalindrome(
        s, 0, static_cast<int>(s.size()) - 1
    );

    if (result)
    {
        cout << "Palindrome" << endl;
    }
    else
    {
        cout << "Not Palindrome" << endl;
    }

    return 0;
}

/*
Pattern Used:
Two Pointer Recursion
Single Recursive Call
Left-Right Pointer State
Character Comparison
Boolean Return Propagation
Early Termination
Read-Only String Processing

Dry Run:

String:
"MADAM"

Index:
 0 1 2 3 4
 M A D A M

Initial Call:
isPalindrome(s, 0, 4)

Downward Journey:

isPalindrome(0, 4)
    Compare s[0] and s[4]
    M == M

    Call isPalindrome(1, 3)

isPalindrome(1, 3)
    Compare s[1] and s[3]
    A == A

    Call isPalindrome(2, 2)

isPalindrome(2, 2)
    Base Case: left >= right
    Return true

Return Journey:

isPalindrome(2, 2) -> true
isPalindrome(1, 3) -> true
isPalindrome(0, 4) -> true

Output:
Palindrome

Mismatch Dry Run:

String:
"HELLO"

isPalindrome(0, 4)
    Compare H and O

    H != O

    Return false immediately.

Output:
Not Palindrome

Time Complexity:
O(N)

Best Case:
O(1), if the first pair mismatches.

Worst Case:
O(N), when all required pairs match
or mismatch occurs near the center.

Each recursive call compares one pair.
At most ceil(N/2) calls are required.

Auxiliary Space Complexity:
O(N)

Maximum recursive call-stack depth is
floor(N/2) + 1, which is O(N).

Important:
1. Left and right are the recursive states.
2. Initially, left = 0 and right = N - 1.
3. Characters at both ends are compared.
4. If characters mismatch, return false.
5. If pointers meet or cross, return true.
6. left + 1 moves towards the center.
7. right - 1 moves towards the center.
8. Only one recursive call is made per step.
9. The function returns bool, not void.
10. Recursive return values propagate to the
    previous function calls.
11. The string is passed using const reference.
12. The original string is not modified.
13. Empty and single-character strings are
    considered palindromes.
14. C++ does not guarantee tail-call optimization,
    so recursion-stack memory must be considered.
*/
