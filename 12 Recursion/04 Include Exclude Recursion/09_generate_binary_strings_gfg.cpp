/*
Question:
Generate all binary strings of length N.

Input:
N = 3

Output:
000
001
010
011
100
101
110
111

Approach:
1. Start with an empty string.
2. If current string length becomes N, print it.
3. Append '0' and recursively generate remaining positions.
4. Remove '0' using pop_back().
5. Append '1' and recursively generate remaining positions.
6. Remove '1' using pop_back().
*/

#include <iostream>
#include <string>
using namespace std;

// Generates all binary strings of length N.
void generateBinaryStrings(
    int N,
    string &current)
{
    // Base Case:
    // Required string length has been reached.
    if (current.size() == N)
    {
        cout << current << endl;
        return;
    }

    // First Choice:
    // Place 0 at the current position.
    current.push_back('0');

    // Recursive Call:
    generateBinaryStrings(N, current);

    // Backtracking:
    current.pop_back();

    // Second Choice:
    // Place 1 at the current position.
    current.push_back('1');

    // Recursive Call:
    generateBinaryStrings(N, current);

    // Backtracking:
    current.pop_back();
}

int main()
{
    int N = 3;

    string current;

    // Initial Recursive Call:
    generateBinaryStrings(N, current);

    return 0;
}

/*
Pattern Used:
Multiple Choice Recursion
Two-Branch Recursion
Decision Tree
Backtracking
String Construction

Dry Run:

N = 3

Initial Call:
generateBinaryStrings(3, "")

Downward Journey:

                         ""
                    /         \
                   0           1
                 /  \        /   \
                00   01     10   11
               / \   / \   / \   / \
             000 001 010 011 100 101 110 111

Base Case:
current.size() == N

Print the completed binary string.

Output:
000
001
010
011
100
101
110
111

Return Journey:

1. Each recursive call returns after generating
   its complete subtree.
2. pop_back() removes the previously selected bit.
3. The next available choice is explored.
4. The function returns after both choices finish.

Time Complexity:
O(N * 2^N)

There are 2^N binary strings.
Printing each string takes O(N).

Auxiliary Space Complexity:
O(N)

Maximum recursion depth = N + 1.
Current string length = N.

Important Observations:

1. Every position has two choices: 0 and 1.
2. There are N positions.
3. Total possible strings = 2^N.
4. Base case checks current.size() == N.
5. push_back() makes a choice.
6. pop_back() restores the previous state.
7. Output is generated at the base case.
8. This is a general two-choice recursion pattern.
*/