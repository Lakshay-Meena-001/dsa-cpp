
/*
Question:
Find the first uppercase character in a string using recursion.

Input:
s = "abCDefG"

Output:
First uppercase character: C

Approach:
1. Start searching from index 0.
2. If index reaches the string size, return '\0'.
3. Check whether the current character is uppercase.
4. If uppercase, return the current character immediately.
5. Otherwise, recursively search from index + 1.
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Finds the first uppercase character using recursion.
char firstUppercase(const string &s, int index)
{
    // Base Case 1:
    // No character remains to be checked.
    if (index == s.size())
    {
        return '\0';
    }

    // Check whether the current character is uppercase.
    if (isupper(static_cast<unsigned char>(s[index])))
    {
        // Base Case 2:
        // First uppercase character found.
        return s[index];
    }

    // Recursive Call:
    // Search in the remaining part of the string.
    return firstUppercase(s, index + 1);
}

int main()
{
    string s = "abCDefG";

    char result = firstUppercase(s, 0);

    if (result == '\0')
    {
        cout << "No uppercase character found." << endl;
    }
    else
    {
        cout << "First uppercase character: "
             << result << endl;
    }

    return 0;
}

/*
Pattern Used:
Linear Recursion
Forward Traversal
Conditional Search
Early Termination
Return Value Propagation

Dry Run:

s = "abCDefG"

firstUppercase(s, 0)
    'a' is lowercase
    firstUppercase(s, 1)

        'b' is lowercase
        firstUppercase(s, 2)

            'C' is uppercase
            return 'C'

Call Flow:
index 0 -> index 1 -> index 2

Return Journey:
index 2 returns 'C'
index 1 returns 'C'
index 0 returns 'C'

Time Complexity:

Best Case: O(1)
Uppercase character is at index 0.

Worst Case: O(n)
No uppercase character exists or it is at the last index.

Auxiliary Space Complexity:
O(n) worst case.
Maximum recursive call-stack depth is O(n).

Important Observations:
1. Search begins from index 0.
2. First uppercase character is returned immediately.
3. Remaining characters are not checked after a match.
4. String is passed by const reference.
5. '\0' is used as the not-found marker.
6. C++ does not guarantee tail-call optimization.
*/
