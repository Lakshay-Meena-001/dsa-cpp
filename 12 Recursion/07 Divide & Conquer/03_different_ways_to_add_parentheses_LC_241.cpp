
/*
    Question:
    Different Ways to Add Parentheses

    LeetCode: 241

    Given an expression containing numbers
    and operators (+, -, *), return all possible
    results by considering every valid way
    to add parentheses.

    Example:

    Input:
    "2-1-1"

    Output:
    [0, 2]

    Pattern:
    Divide and Conquer + Recursion + Memoization
*/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    // Store previously calculated expressions
    unordered_map<string, vector<int>> memo;

    vector<int> solve(string expression)
    {
        // Check whether this expression was solved before
        if (memo.count(expression))
        {
            return memo[expression];
        }

        vector<int> results;

        // Try every operator as a splitting point
        for (int i = 0; i < (int)expression.size(); i++)
        {
            char op = expression[i];

            // Process only valid operators
            if (op == '+' || op == '-' || op == '*')
            {
                // Divide expression into left and right parts
                string left = expression.substr(0, i);

                string right = expression.substr(i + 1);

                // Recursively solve both expressions
                vector<int> leftResults = solve(left);

                vector<int> rightResults = solve(right);

                // Combine every possible pair of results
                for (int a : leftResults)
                {
                    for (int b : rightResults)
                    {
                        if (op == '+')
                        {
                            results.push_back(a + b);
                        }
                        else if (op == '-')
                        {
                            results.push_back(a - b);
                        }
                        else if (op == '*')
                        {
                            results.push_back(a * b);
                        }
                    }
                }
            }
        }

        // Base Case:
        // No operator means the expression is one number
        if (results.empty())
        {
            results.push_back(stoi(expression));
        }

        // Save results for future reuse
        memo[expression] = results;

        return results;
    }

public:
    vector<int> diffWaysToCompute(string expression)
    {
        // Clear memoization for a fresh test case
        memo.clear();

        return solve(expression);
    }
};

int main()
{
    Solution obj;

    string expression = "2*3-4*5";

    vector<int> result =
        obj.diffWaysToCompute(expression);

    cout << "Expression: " << expression << "\n";

    cout << "Possible Results: ";

    for (int x : result)
    {
        cout << x << " ";
    }

    cout << "\n";

    return 0;
}

/*
    THEORY BLOCK

    1. Pattern Used:
       Divide and Conquer + Recursion + Memoization.

    2. State Design:
       solve(expression) returns vector<int>.

       Each expression can have multiple possible
       evaluation results.

    3. Divide:
       Every operator is considered as a
       possible splitting point.

    4. Conquer:
       Recursively calculate left and right
       expression results.

    5. Combine:
       Apply the selected operator to every
       possible pair of left and right results.

    6. Base Case:
       If no operator exists, convert the
       expression into an integer using stoi().

    7. Memoization:
       unordered_map stores previously calculated
       expression results.

    8. Time Complexity:
       The number of distinct expressions is
       polynomial in the input string length.

       However, the number of possible results
       can grow according to Catalan numbers.

       Total work is output-sensitive and can
       still be exponential.

       Memoization avoids recomputing identical
       expressions but cannot eliminate the cost
       of generating all required results.

    9. Auxiliary Space:
       Memoization stores expression results.
       Recursion stack depends on expression depth.
       Returned result vectors can be exponential.

    10. Important Observations:
        - Multiple results are required.
        - Every operator is a splitting point.
        - Operator order must be preserved.
        - Subtraction is leftResult - rightResult.
        - Duplicate results must not be removed.
        - Memoization avoids repeated subproblems.
*/
