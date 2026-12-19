
/*
Question:
Word Search (LeetCode 79)

Input:
A character matrix board and a string word.

Output:
true if the word exists in the board.
false otherwise.

Approach:
1. Traverse every cell of the board.
2. Every cell matching word[0] can be a starting point.
3. Use recursion to match the next character.
4. Check four directions: Down, Up, Right, Left.
5. Temporarily mark a visited cell using '#'.
6. Never reuse a cell in the same path.
7. Restore the original character after exploration.
8. Return true as soon as one valid path is found.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution
{
private:
    int m;
    int n;

    bool solve(vector<vector<char>> &board, string &word, int row, int col, int index)
    {
        // Step 1: Word completely matched
        if (index == word.size())
        {
            return true;
        }

        // Step 2: Check boundaries
        if (row < 0 || col < 0 || row >= m || col >= n)
        {
            return false;
        }

        // Step 3: Check visited cell
        if (board[row][col] == '#')
        {
            return false;
        }

        // Step 4: Check character match
        if (board[row][col] != word[index])
        {
            return false;
        }

        // Step 5: Store original character
        char original = board[row][col];

        // Step 6: Mark current cell as visited
        board[row][col] = '#';

        // Step 7: Explore four directions

        // Down
        bool down = solve(board, word, row + 1, col, index + 1);

        // Up
        bool up = false;

        if (!down)
        {
            up = solve(board, word, row - 1, col, index + 1);
        }

        // Right
        bool right = false;

        if (!down && !up)
        {
            right = solve(board, word, row, col + 1, index + 1);
        }

        // Left
        bool left = false;

        if (!down && !up && !right)
        {
            left = solve(board, word, row, col - 1, index + 1);
        }

        // Step 8: Combine results
        bool found = down || up || right || left;

        // Step 9: Undo visited state
        board[row][col] = original;

        return found;
    }

public:
    bool exist(vector<vector<char>> &board, string word)
    {
        m = board.size();
        n = board[0].size();

        // Try every cell as a starting point
        for (int row = 0; row < m; row++)
        {
            for (int col = 0; col < n; col++)
            {
                if (board[row][col] == word[0])
                {
                    if (solve(
                            board,
                            word,
                            row,
                            col,
                            0))
                    {
                        return true;
                    }
                }
            }
        }

        return false;
    }
};

int main()
{
    vector<vector<char>> board =
        {
            {'A', 'B', 'C', 'E'},
            {'S', 'F', 'C', 'S'},
            {'A', 'D', 'E', 'E'}};

    string word = "ABCCED";

    Solution solution;

    bool answer = solution.exist(board, word);

    if (answer)
    {
        cout << "Word exists." << endl;
    }
    else
    {
        cout << "Word does not exist." << endl;
    }

    return 0;
}

/*
========================================================
THEORY AND COMPLETE DRY RUN
========================================================

1. PATTERN USED

   Recursion + Backtracking + DFS on Grid

   We search for a sequence of characters
   by moving through adjacent cells.

   Choose:
       Select a matching cell.

   Explore:
       Search the next character in
       four possible directions.

   Undo:
       Restore the original character
       of the current cell.

2. STATE DESIGN

   row:
       Current row.

   col:
       Current column.

   index:
       Index of the character to match
       in the target word.

   board:
       Character matrix.

   word:
       Target string.

   Important:
       index increases only after
       matching the current character.

3. BASE CASES

   Case 1:
       index == word.size()

       All characters matched.
       Return true.

   Case 2:
       Current position outside board.

       Return false.

   Case 3:
       Current cell already visited.

       Return false.

   Case 4:
       Current character does not match.

       Return false.

4. DRY RUN

   Board:

       A B C E
       S F C S
       A D E E

   Word:

       ABCCED

   Starting point:

       (0, 0) = A

   Required sequence:

       A -> B -> C -> C -> E -> D

5. DOWNWARD JOURNEY

   Initial call:

       solve(0, 0, 0)

       Current cell = A
       Required character = A

       Match!

       Mark A as '#'.

       Board temporarily:

       # B C E
       S F C S
       A D E E

   Explore Down:

       solve(1, 0, 1)

       Current cell = S
       Required character = B

       S != B

       Return false.

   Explore Up:

       solve(-1, 0, 1)

       Out of bounds.

       Return false.

   Explore Right:

       solve(0, 1, 1)

       Current cell = B
       Required character = B

       Match!

       Mark B as '#'.

       Board:

       # # C E
       S F C S
       A D E E

   Continue from B.

       Required character = C.

       Down -> F, mismatch.
       Up -> out of bounds.
       Right -> C, match!

   Mark this C as '#'.

       Required character = C.

       Down -> C at (1, 2), match!

   Mark this C as '#'.

       Required character = E.

       Down -> E at (2, 2), match!

   Mark E as '#'.

       Required character = D.

       Down -> out of bounds.
       Up -> C, already visited.
       Right -> E at (2, 3), mismatch.
       Left -> D at (2, 1), match!

   Mark D as '#'.

       Required index = 6.

       word.size() = 6.

       index == word.size()

       Return true.

6. RETURN JOURNEY

   The successful result travels upward:

       D returns true.
       E returns true.
       C returns true.
       C returns true.
       B returns true.
       A returns true.

   Before each successful return,
   the corresponding cell is restored.

   Final board:

       A B C E
       S F C S
       A D E E

   Original board is preserved.

7. FINAL OUTPUT

       Word exists.

       true

8. TIME COMPLEXITY

   Let:

       m = number of rows
       n = number of columns
       L = length of word

   We may start searching from every cell.

       Number of starting cells = m * n

   From each starting cell:

       First move can have at most 4 choices.

       Subsequent moves have at most
       3 choices because the previous
       cell cannot be revisited.

   Search tree upper bound:

       O(4 * 3^(L-1))

   Total:

       O(m * n * 4 * 3^(L-1))

   Common simplified form:

       O(m * n * 3^L)

   This is an upper bound. Character
   mismatches and boundaries often prune
   the search much earlier.

9. AUXILIARY SPACE COMPLEXITY

   Maximum recursion depth:

       O(L)

   Each call stores a constant number
   of variables.

   No separate visited matrix is used.

   The board itself is temporarily modified
   and restored.

   Auxiliary space:

       O(L)

10. OUTPUT SPACE COMPLEXITY

   We return only one boolean.

       O(1)

11. IMPORTANT OBSERVATIONS

   1. Unlike Rat in a Maze, the starting
      position is not fixed.

   2. We must try every cell that matches
      the first character.

   3. The index represents progress
      through the target word.

   4. Each successful move increases index
      by exactly one.

   5. Only horizontal and vertical
      movements are allowed.

   6. Diagonal movements are not allowed.

   7. A cell cannot be reused in one path.

   8. Marking a cell prevents cycles.

   9. Restoring a cell allows other
      alternative paths to use it.

   10. The board is used as the visited
       structure, avoiding an extra matrix.

   11. The marker '#' is safe under the
       standard uppercase-letter constraints.

   12. We return true immediately when
       one complete path is found.

   13. We do not need to generate every
       valid path because the question
       asks only whether the word exists.

   14. Boolean OR allows early termination
       as soon as one direction succeeds.

   15. The original board must be restored
       even when a successful path is found.

   16. This is a classic example of
       path-specific backtracking.

========================================================
END OF THEORY
========================================================
*/
