/*
Question:
Generate all combinations of well-formed parentheses
using n pairs of parentheses.

LeetCode 22: Generate Parentheses

Input:
n = 3

Output:
((()))
(()())
(())()
()(())
()()()

Approach:
1. Start with an empty string.
2. Maintain open and close counters.
3. Add '(' if open < n.
4. Add ')' if close < open.
5. When open == n and close == n, store the string.
6. Backtrack after exploring each choice.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Generates all valid parentheses combinations.
void generateParentheses(int n, int open, int close, string &current, vector<string> &result)
{
    // Base Case:
    // All opening and closing parentheses have been used.
    if (open == n && close == n)
    {
        result.push_back(current);
        return;
    }

    // Choice 1:
    // Add opening parenthesis if available.
    if (open < n)
    {
        current.push_back('(');

        // Recursive Call:
        generateParentheses(n, open + 1, close, current, result);

        // Backtracking:
        current.pop_back();
    }

    // Choice 2:
    // Add closing parenthesis only when
    // an unmatched opening parenthesis exists.
    if (close < open)
    {
        current.push_back(')');

        // Recursive Call:
        generateParentheses(n, open, close + 1, current, result);

        // Backtracking:
        current.pop_back();
    }
}

int main()
{
    int n = 3;

    string current;
    vector<string> result;

    // Initial Recursive Call:
    generateParentheses(n, 0, 0, current, result);

    cout << "Valid Parentheses Combinations:" << endl;

    for (const string &combination : result)
    {
        cout << combination << endl;
    }

    return 0;
}

/*
Pattern Used:
Constraint-Based Backtracking
Multiple Choice Recursion
State-Based Decision Making
String Construction
Valid Combination Generation

Dry Run:

n = 3

Initial State:
current = ""
open = 0
close = 0

Downward Journey:

                         ""
                         |
                         (
                    /         \
                   ((          ()
                  /              \
                (((              ()(
                 |                |
              ((()              ()()
                 |                |
              ((())              ()()(
                 |                |
              ((()))             ()()()

Other valid paths:

(()())
(())()
()(())

Base Case:
open == n && close == n

Store the completed string.

Detailed Choice Explanation:

At State 1:
current = "(("
open = 2
close = 0

Opening Choice:
2 < 3 -> Allowed.

Closing Choice:
0 < 2 -> Allowed.

Both choices are valid.

At State 2:
current = "(()"
open = 2
close = 1

Opening Choice:
2 < 3 -> Allowed.

Closing Choice:
1 < 2 -> Allowed.

Both choices are valid.

Return Journey:

1. Explore opening parenthesis branch.
2. Return from recursive call.
3. Remove '(' using pop_back().
4. Explore closing parenthesis branch if valid.
5. Return from recursive call.
6. Remove ')' using pop_back().

Time Complexity:
O(Cn * N)

Where:
N = 2 * n
Cn = number of valid combinations.

Cn is the nth Catalan number.

Number of valid combinations:
Cn = (1 / (n + 1)) * (2n choose n)

Each valid string contains 2n characters,
so storing each string takes O(n) time.

Auxiliary Space Complexity:
O(N)

Recursion depth is at most 2n.
Current string requires O(2n) space.

Output Space Complexity:
O(Cn * N)

Important Observations:

1. Total parentheses required = 2 * n.
2. Exactly n opening parentheses are required.
3. Exactly n closing parentheses are required.
4. Opening is allowed while open < n.
5. Closing is allowed only while close < open.
6. close can never become greater than open.
7. Invalid combinations are never generated.
8. Base case stores only completed valid strings.
9. open and close are important recursive states.
10. pop_back() restores the previous string.
11. This is constraint-based backtracking.
12. The number of valid combinations follows Catalan numbers.
*/