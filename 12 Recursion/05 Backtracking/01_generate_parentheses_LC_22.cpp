
/*
Question:
Generate all combinations of well-formed parentheses
using n pairs of parentheses.

Input:
n = 3

Output:
((()))
(()())
(())()
()(())
()()()

Approach:
1. Start with an empty string and zero opening and closing brackets.
2. Track the number of opening brackets used using open.
3. Track the number of closing brackets used using close.
4. If open < n, add an opening bracket '('.
5. Recursively explore the state after adding '('.
6. After returning, remove '(' using pop_back().
7. If close < open, add a closing bracket ')'.
8. Recursively explore the state after adding ')'.
9. After returning, remove ')' using pop_back().
10. When current.size() == 2 * n, store the complete valid string.
11. Continue until every valid combination has been generated.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Generates all well-formed parentheses using backtracking.
void generateParentheses(int n, int open, int close, string &current, vector<string> &result)
{
    // Base Case:
    // All n opening and n closing brackets have been used.
    if (current.size() == 2 * n)
    {
        // Store the complete valid combination.
        result.push_back(current);
        return;
    }

    // Opening Bracket Choice:
    // Add '(' only if fewer than n opening brackets have been used.
    if (open < n)
    {
        // Choose:
        // Add an opening bracket to the current string.
        current.push_back('(');

        // Explore:
        // Recursively generate the remaining parentheses.
        generateParentheses(n, open + 1, close, current, result);

        // Undo:
        // Remove the opening bracket to restore the previous state.
        current.pop_back();
    }

    // Closing Bracket Choice:
    // Add ')' only if closing brackets are fewer than opening brackets.
    if (close < open)
    {
        // Choose:
        // Add a closing bracket to the current string.
        current.push_back(')');

        // Explore:
        // Recursively generate the remaining parentheses.
        generateParentheses(n, open, close + 1, current, result);

        // Undo:
        // Remove the closing bracket to restore the previous state.
        current.pop_back();
    }
}

int main()
{
    int n = 3;

    // Stores the parentheses currently being generated.
    string current;

    // Stores all valid combinations.
    vector<string> result;

    // Initial Recursive Call:
    // Start with zero opening and zero closing brackets.
    generateParentheses(n, 0, 0, current, result);

    // Print all generated combinations.
    cout << "All Valid Parentheses Combinations:" << endl;

    for (const string &combination : result)
    {
        cout << combination << endl;
    }

    return 0;
}

/*
Pattern Used:
Constraint-Based Generation
Backtracking
Choose -> Explore -> Undo
State Space Tree
Validity Checking
Pruning
String Construction
Void Recursion
Result Collection at Base Case

Dry Run:

Input:
n = 2

Required:
2 opening brackets '('
2 closing brackets ')'

Initial State:
current = ""
open = 0
close = 0

Initial Call:
generateParentheses(2, 0, 0, "", result)

Important Rules:

1. Opening bracket is allowed when:
   open < n

2. Closing bracket is allowed when:
   close < open

3. A complete combination is generated when:
   current.size() == 2 * n

Downward Journey:

                         current = ""
                         open = 0
                         close = 0
                              |
                         Add '('
                              |
                         current = "("
                         open = 1
                         close = 0
                         /             \
                    Add '('          Add ')'
                       |                 |
                 current = "(("     current = "()"
                 open = 2            open = 1
                 close = 0           close = 1
                      |                  |
                   Add ')'            Add '('
                      |                  |
                current = "(()"    current = "()("
                open = 2            open = 2
                close = 1           close = 1
                      |                  |
                   Add ')'            Add ')'
                      |                  |
                current = "(())"   current = "()()"
                open = 2            open = 2
                close = 2           close = 2
                      |                  |
                   Base Case          Base Case
                      |                  |
                 Store (())          Store ()()

Detailed Execution:

1. Initial Call:

   generateParentheses(2, 0, 0, "", result)

   current = ""
   open = 0
   close = 0

2. Opening Bracket Choice:

   Check:
   open < n

   0 < 2 -> true

   Add '('.

   current = "("
   open = 1
   close = 0

   Recursive Call:

   generateParentheses(2, 1, 0, "(", result)

3. First Choice: Add Another Opening Bracket

   Check:
   open < n

   1 < 2 -> true

   Add '('.

   current = "(("
   open = 2
   close = 0

   Recursive Call:

   generateParentheses(2, 2, 0, "((", result)

4. Try Opening Bracket Again:

   Check:
   open < n

   2 < 2 -> false

   No opening bracket can be added.

5. Try Closing Bracket:

   Check:
   close < open

   0 < 2 -> true

   Add ')'.

   current = "(()"
   open = 2
   close = 1

   Recursive Call:

   generateParentheses(2, 2, 1, "(()", result)

6. Try Opening Bracket:

   Check:
   open < n

   2 < 2 -> false

   Opening bracket is not allowed.

7. Try Closing Bracket:

   Check:
   close < open

   1 < 2 -> true

   Add ')'.

   current = "(())"
   open = 2
   close = 2

   Recursive Call:

   generateParentheses(2, 2, 2, "(())", result)

8. Base Case:

   current.size() == 2 * n

   4 == 4 -> true

   Store "(())" in result.

   Return.

9. Return Journey:

   The last recursive call returns.

   Remove ')' using pop_back().

   current = "(()"

   The function at current = "(()" has no more valid choices.
   It returns to the state current = "((".

10. Backtracking:

    Remove ')' from current = "((" state.

    No closing bracket was added to this state after the
    recursive call returned, so its current string remains "((".

    The function at current = "((" has completed its choices.
    It returns to current = "(".

11. Backtracking:

    Remove the second '('.

    current = "("
    open = 1
    close = 0

    Now the first opening-bracket choice is completely explored.

12. Second Choice: Add Closing Bracket

    At current = "(", check:

    close < open

    0 < 1 -> true

    Add ')'.

    current = "()"
    open = 1
    close = 1

    Recursive Call:

    generateParentheses(2, 1, 1, "()", result)

13. Try Opening Bracket:

    Check:
    open < n

    1 < 2 -> true

    Add '('.

    current = "()("
    open = 2
    close = 1

    Recursive Call:

    generateParentheses(2, 2, 1, "()(", result)

14. Try Closing Bracket:

    Check:
    close < open

    1 < 2 -> true

    Add ')'.

    current = "()()"
    open = 2
    close = 2

    Recursive Call:

    generateParentheses(2, 2, 2, "()()", result)

15. Base Case:

    current.size() == 2 * n

    4 == 4 -> true

    Store "()()" in result.

    Return.

16. Final Backtracking:

    All recursive calls return.
    Every added bracket is removed from current.
    The original empty string is restored.

Final Output:

(())
()()

Return Journey:

The function explores every valid choice before returning.

generateParentheses(2, 2, 2, "(())")
    Base Case -> Store "(())" -> Return

generateParentheses(2, 2, 1, "(()")
    Choices completed -> Return

generateParentheses(2, 2, 0, "((")
    Choices completed -> Return

generateParentheses(2, 1, 0, "(")
    Opening and closing branches completed -> Return

generateParentheses(2, 2, 2, "()()")
    Base Case -> Store "()()" -> Return

generateParentheses(2, 1, 1, "()")
    Choices completed -> Return

generateParentheses(2, 0, 0, "")
    All valid combinations generated -> Return

Time Complexity:
O(Cn * n)

Where:
Cn = (1 / (n + 1)) * (2n choose n)

Explanation:
1. The number of valid parentheses combinations is the nth
   Catalan number, Cn.
2. The recursion explores valid prefixes rather than all
   possible arrangements of 2n brackets.
3. The number of nodes in this valid-prefix recursion tree
   is O(Cn).
4. At every complete combination, current is copied into
   result, which takes O(n) time.
5. Therefore, output construction and copying require
   O(Cn * n) time.

Auxiliary Space Complexity:
O(n)

Explanation:
1. Every recursive call adds exactly one bracket.
2. Maximum recursion depth is 2n + 1 calls.
3. The current string contains at most 2n characters.
4. The recursion stack and current string therefore
   require O(n) auxiliary space.

Output Space Complexity:
O(Cn * n)

Explanation:
1. There are Cn valid combinations.
2. Every combination contains exactly 2n characters.
3. The result vector stores all these strings.

Therefore, output storage requires O(Cn * n) space.

Important Observations:

1. This problem uses Constraint-Based Generation.
   We generate only those choices that can lead to valid answers.

2. The recursive state consists of:
   n, open, close, current and result.

3. open represents the number of opening brackets used so far.

4. close represents the number of closing brackets used so far.

5. The maximum number of opening brackets is n.

6. The maximum number of closing brackets is n.

7. The opening bracket condition is:
   open < n

8. The closing bracket condition is:
   close < open

9. The condition close < open ensures that we never create
   a prefix with more closing brackets than opening brackets.

10. An important invariant is:
    0 <= close <= open <= n

    Every recursive state must satisfy this invariant.

11. The base case is:
    current.size() == 2 * n

12. At the base case, exactly n opening and n closing
    brackets have been used.

13. Every generated string is valid because the closing
    bracket condition is checked before adding ')'.

14. We do not need a separate invalid-string check at the
    base case because invalid prefixes are never generated.

15. The two choices are not always available simultaneously.
    Their availability depends on the current state.

16. push_back('(') and push_back(')') perform the Choose operation.

17. Recursive calls perform the Explore operation.

18. pop_back() performs the Undo operation.

19. Backtracking restores current to its previous state after
    each recursive branch.

20. open and close are passed by value.
    Each recursive call receives its own copies of these counters.
    Therefore, we do not need to manually decrement them.

21. current and result are passed by reference to avoid
    unnecessary copying during recursive calls.

22. The input n is passed by value because it is not modified.

23. The output order depends on the order of recursive choices.
    Since '(' is explored before ')', combinations beginning
    with the opening-choice branch appear first.

24. For n = 1, the output is:
    ()

25. For n = 2, the output is:
    (())
    ()()

26. For n = 3, the output is:
    ((()))
    (()())
    (())()
    ()(())
    ()()()

27. The number of valid combinations is given by the Catalan number:

    Cn = (1 / (n + 1)) * (2n choose n)

28. For n = 3:
    C3 = 5

29. For n = 0, the empty string is the only valid combination.
    The initial call immediately reaches the base case and
    stores "".

30. This problem demonstrates an important difference between
    Include/Exclude recursion and constraint-based generation.

    Include/Exclude:
    Both choices are generally explored at every index.

    Constraint-Based Generation:
    A choice is explored only when its condition is satisfied.

31. This pattern is useful in:
    Generate Parentheses,
    N-Queens,
    Sudoku Solver,
    M Coloring Problem,
    and other constraint-based search problems.

32. Recursion depth is O(n), even though the total number
    of generated answers grows exponentially.

33. C++ does not guarantee tail-call optimization.
    Do not assume recursive stack memory will be eliminated.

34. The main() function is included for local compilation.
    On LeetCode, submit the Solution class and its
    generateParenthesis() method, not this driver code.
*/
