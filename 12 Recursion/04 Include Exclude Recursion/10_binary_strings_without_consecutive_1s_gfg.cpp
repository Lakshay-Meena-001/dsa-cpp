/*
Question:
Generate all binary strings of length N
without consecutive 1s.

Input:
N = 3

Output:
000
001
010
100
101

Approach:
1. Start with an empty string.
2. If string length becomes N, print it.
3. Append 0 and recursively explore.
4. Append 1 only if the previous bit is not 1.
5. Backtrack after every recursive call.
*/

#include <iostream>
#include <string>
using namespace std;

// Generates binary strings without consecutive 1s.
void generateBinaryStrings(int N, string &current, int lastBit)
{
    // Base Case:
    // Required string length has been reached.
    if (current.size() == N)
    {
        cout << current << endl;
        return;
    }

    // Choice 1:
    // Append 0. Zero is always allowed.
    current.push_back('0');

    // Recursive Call:
    // The previous bit is now 0.
    generateBinaryStrings(N, current, 0);

    // Backtracking:
    current.pop_back();

    // Choice 2:
    // Append 1 only when previous bit is not 1.
    if (lastBit != 1)
    {
        current.push_back('1');

        // Recursive Call:
        // The previous bit is now 1.
        generateBinaryStrings(N, current, 1);

        // Backtracking:
        current.pop_back();
    }
}

int main()
{
    int N = 3;

    string current;

    // Initial Recursive Call:
    // Initially there is no previous 1.
    generateBinaryStrings(N, current, 0);

    return 0;
}

/*
Pattern Used:
Constraint-Based Recursion
Multiple Choice Recursion
Backtracking
State-Based Decision Making

Dry Run:

N = 3

Initial Call:
generateBinaryStrings(3, "", 0)

Downward Journey:

Start:
""

Choose 0:
"0"

From "0":
    Choose 0 -> "00"
        Choose 0 -> "000"
        Choose 1 -> "001"

    Choose 1 -> "01"
        Previous bit = 1
        Only 0 is allowed -> "010"

Backtrack to root.

Choose 1:
"1"

From "1":
    Previous bit = 1.
    Only 0 is allowed -> "10"

From "10":
    Choose 0 -> "100"
    Choose 1 -> "101"

Final Output:
000
001
010
100
101

Return Journey:

1. Each recursive call explores its valid choices.
2. pop_back() restores the previous string.
3. Invalid choices are never explored.
4. Calls return after completing their valid branches.

Time Complexity:
O(N * 2^N)

Worst-case upper bound:
There can be at most 2^N binary strings,
and printing each requires O(N).

Actual valid strings are fewer.

Auxiliary Space Complexity:
O(N)

Recursion depth and current string require O(N).

Important Observations:

1. Every position does not always have two choices.
2. Previous decision can restrict the next choice.
3. lastBit is additional recursive state.
4. Zero is always allowed.
5. One is allowed only when lastBit != 1.
6. Invalid branches are never explored.
7. This is constraint-based recursion.
8. The same thinking appears in many backtracking problems.
*/