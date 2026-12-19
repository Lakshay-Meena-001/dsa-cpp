
#include <iostream>
using namespace std;

/*
    Question:
    Find the length of a string using recursion.

    Input:
    cat

    Output:
    3

    Approach:
    1. Traverse the C-style string using a pointer.
    2. If the current character is '\0', return 0.
    3. Otherwise, count the current character as 1.
    4. Recursively calculate the length of the remaining string.
*/

int recursiveLength(const char* s)
{
    // Base Case
    if (*s == '\0')
    {
        return 0;
    }

    // Recursive Call
    return 1 + recursiveLength(s + 1);
}

int main()
{
    const char text[] = "recursion";

    int length = recursiveLength(text);

    cout << "String: " << text << endl;
    cout << "Length: " << length << endl;

    return 0;
}

/*
    THEORY

    Pattern Used:
    Linear Recursion / Pointer Traversal

    Base Case:
    *s == '\0'

    Recursive Relation:
    1 + recursiveLength(s + 1)

    Call Flow:
    Move pointer one character forward in every call.

    Return Journey:
    Each call adds 1 while returning.

    Time Complexity:
    O(n)
    Every character is visited exactly once.

    Auxiliary Space Complexity:
    O(n)
    Maximum recursion depth is n + 1 calls.

    Important Observations:
    1. No string copying occurs.
    2. Pointer arithmetic moves to the next character.
    3. Null terminator identifies the end of a C-style string.
    4. C++ does not guarantee tail-call optimization.
*/
