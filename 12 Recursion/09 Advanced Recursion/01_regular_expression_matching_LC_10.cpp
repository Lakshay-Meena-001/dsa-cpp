
/*
Question:
Given an input string s and a pattern p, implement
regular expression matching with support for:

1. '.' Matches any single character.
2. '*' Matches zero or more occurrences of the
   preceding element.

The entire input string must match the pattern.

Input:
s = "aab"
p = "c*a*b"

Output:
true

Approach:
1. Use two indices i and j to represent the
   remaining portions of s and p.
2. Check whether current characters match.
3. If the next pattern character is '*',
   explore two possibilities:
   a. Skip the current character and '*'.
   b. Consume one matching input character
      while keeping the pattern index unchanged.
4. Otherwise, consume one character from both.
5. Store calculated states in a 2D memoization table.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution
{
private:
    string s;
    string p;

    vector<vector<int>> dp;

    // Checks whether remaining portions of s and p match.
    bool solve(int i, int j)
    {
        // Base Case:
        // If the pattern is completely consumed,
        // the input string must also be completely consumed.
        if (j == p.length())
        {
            return i == s.length();
        }

        // Memoization:
        // Return the previously calculated result
        // if this state has already been visited.
        if (dp[i][j] != -1)
        {
            return dp[i][j];
        }

        // Check whether the current characters match.
        // '.' can match any single character.
        bool firstMatch = (i < s.length() && (s[i] == p[j] || p[j] == '.'));

        bool answer = false;

        // Check whether the next pattern character is '*'.
        if (j + 1 < p.length() && p[j + 1] == '*')
        {
            // Choice 1:
            // Treat the current character and '*'
            // as zero occurrences.
            bool zeroOccurrences = solve(i, j + 2);

            // Choice 2:
            // If current characters match,
            // consume one input character.
            // Keep j unchanged because '*' can
            // match the same element again.
            bool oneOrMoreOccurrences = firstMatch && solve(i + 1, j);

            // Either interpretation can produce a match.
            answer = zeroOccurrences || oneOrMoreOccurrences;
        }
        else
        {
            // Normal character matching:
            // Both input and pattern advance by one.
            answer = firstMatch && solve(i + 1, j + 1);
        }

        // Store the result of the current state.
        dp[i][j] = answer;

        return answer;
    }

public:
    bool isMatch(string input, string pattern)
    {
        s = input;
        p = pattern;

        int m = s.length();
        int n = p.length();

        // -1 means the state has not been calculated.
        dp.assign(m + 1, vector<int>(n + 1, -1));

        return solve(0, 0);
    }
};

int main()
{
    Solution solution;

    string s = "aab";
    string p = "c*a*b";

    bool result = solution.isMatch(s, p);

    cout << boolalpha;
    cout << "Input String: " << s << endl;
    cout << "Pattern: " << p << endl;
    cout << "Match: " << result << endl;

    return 0;
}

/*
THEORY: REGULAR EXPRESSION MATCHING (LC 10)

1. Pattern:
   Recursive Parsing + Complex State +
   Branching Recursion + Memoization.

2. Recursive State:
   solve(i, j)

   i = Current index in input string.
   j = Current index in pattern string.

   Contract:
   Returns whether s[i...m-1] completely
   matches p[j...n-1].

3. Character Matching:
   firstMatch =
   (i < m) &&
   (s[i] == p[j] || p[j] == '.')

4. Base Case:
   If j == n:
       Return i == m.

   Both strings must be completely consumed.

5. Recursive Transitions:

   Case A: Next pattern character is '*'.

   Choice 1: Zero occurrences.
       solve(i, j + 2)

   Choice 2: One or more occurrences.
       firstMatch && solve(i + 1, j)

   Final:
       solve(i, j + 2) ||
       (firstMatch && solve(i + 1, j))

   Case B: No '*'.

       firstMatch && solve(i + 1, j + 1)

6. Memoization:
   dp[i][j] stores the answer of each state.

   -1 = Not calculated
    0 = False
    1 = True

7. Downward Journey:
   Recursive calls move through smaller remaining
   portions of the input and/or pattern.

8. Return Journey:
   The results of zero-occurrence and consumption
   branches are combined using logical OR.
   Results are stored in the memoization table.

9. Time Complexity:
   O(m * n)

   There are at most (m + 1) * (n + 1) states.
   Each state performs constant work apart from
   recursive calls, whose results are memoized.

10. Auxiliary Space:
    O(m * n) for the memoization table.
    O(m + n) upper bound for recursive call stack.

11. Total Auxiliary Space:
    O(m * n).

12. Important Observations:

    - '.' matches exactly one character.
    - '*' applies to its preceding element.
    - '*' can represent zero occurrences.
    - '*' can consume one character and remain
      at the same pattern position.
    - Two indices are sufficient to represent
      the remaining subproblem.
    - Substrings are not created or copied.
    - Repeated states are avoided using memoization.
    - Full string matching is required.

13. Interview Follow-ups:

    - Convert memoization to bottom-up DP.
    - Explain why the naive recursive approach
      can be exponential.
    - Explain the difference between '*' in
      regular expressions and wildcard matching.
    - Derive the recurrence independently.
    - Discuss space optimization limitations.

*/
