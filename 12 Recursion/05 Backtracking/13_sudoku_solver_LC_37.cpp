
/*
Question:
Sudoku Solver (LeetCode 37)

Input:
A 9 x 9 Sudoku board.
Empty cells are represented by '.'.

Output:
Modify the board in-place to produce
a valid completed Sudoku solution.

Approach:
1. Find the next empty cell.
2. If no empty cell exists, return true.
3. Try digits from '1' to '9'.
4. Check row, column and 3 x 3 box constraints.
5. If the digit is safe:
   Choose the digit by placing it.
   Explore the remaining board recursively.
   If successful, return true.
   Otherwise, undo the digit.
6. If no digit works, return false.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    // Check whether a digit can be placed safely
    bool isSafe(vector<vector<char>> &board, int row, int col, char digit)
    {
        // Step 1: Check current row
        for (int j = 0; j < 9; j++)
        {
            if (board[row][j] == digit)
            {
                return false;
            }
        }

        // Step 2: Check current column
        for (int i = 0; i < 9; i++)
        {
            if (board[i][col] == digit)
            {
                return false;
            }
        }

        // Step 3: Find top-left corner of 3 x 3 box
        int boxRow = (row / 3) * 3;
        int boxCol = (col / 3) * 3;

        // Step 4: Check current 3 x 3 box
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[boxRow + i][boxCol + j] == digit)
                {
                    return false;
                }
            }
        }

        // All three constraints are satisfied
        return true;
    }

    // Recursively solve the Sudoku
    bool solve(vector<vector<char>> &board)
    {
        // Step 1: Find an empty cell
        for (int row = 0; row < 9; row++)
        {
            for (int col = 0; col < 9; col++)
            {
                if (board[row][col] == '.')
                {
                    // Step 2: Try digits from 1 to 9
                    for (char digit = '1'; digit <= '9'; digit++)
                    {
                        // Step 3: Check whether digit is safe
                        if (isSafe(board, row, col, digit))
                        {
                            // Step 4: Choose
                            board[row][col] = digit;

                            // Step 5: Explore
                            if (solve(board))
                            {
                                return true;
                            }

                            // Step 6: Undo
                            board[row][col] = '.';
                        }
                    }

                    // No digit worked in this empty cell
                    return false;
                }
            }
        }

        // Step 7: No empty cell remains
        return true;
    }

public:
    void solveSudoku(vector<vector<char>> &board)
    {
        solve(board);
    }
};

int main()
{
    vector<vector<char>> board =
        {
            {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
            {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
            {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
            {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
            {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
            {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
            {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
            {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
            {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};

    Solution solution;

    solution.solveSudoku(board);

    cout << "Solved Sudoku:" << endl;

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            cout << board[i][j] << " ";
        }

        cout << endl;
    }

    return 0;
}

/*
========================================================
THEORY AND COMPLETE DRY RUN
========================================================

1. PATTERN USED

   Recursion + Backtracking + Constraint Checking

   We fill empty Sudoku cells one at a time.

   Choose:
       Place a valid digit.

   Explore:
       Recursively solve the remaining cells.

   Undo:
       Restore the cell to '.' if the
       recursive attempt fails.

2. STATE DESIGN

   board:
       Current Sudoku configuration.

   row:
       Current empty cell's row.

   col:
       Current empty cell's column.

   digit:
       Digit currently being tested.

   solve():
       Returns true if the remaining
       Sudoku can be completed.

3. BASE CASE

   When no empty cell remains:

       return true;

   This means the complete board
   has been successfully filled.

4. CONSTRAINTS

   A digit must be absent from:

       1. Current row.
       2. Current column.
       3. Current 3 x 3 box.

   If any constraint fails:

       return false;

5. 3 x 3 BOX FORMULA

   boxRow = (row / 3) * 3;

   boxCol = (col / 3) * 3;

   Example:

       row = 4
       col = 5

       boxRow = (4 / 3) * 3
              = 1 * 3
              = 3

       boxCol = (5 / 3) * 3
              = 1 * 3
              = 3

   Therefore, the current box starts at:

       (3, 3)

   Its rows are 3, 4, 5.
   Its columns are 3, 4, 5.

6. DRY RUN

   Initial board:

       5 3 . | . 7 . | . . .
       6 . . | 1 9 5 | . . .
       . 9 8 | . . . | . 6 .
       ------+-------+------
       8 . . | . 6 . | . . 3
       4 . . | 8 . 3 | . . 1
       7 . . | . 2 . | . . 6
       ------+-------+------
       . 6 . | . . . | 2 8 .
       . . . | 4 1 9 | . . 5
       . . . | . 8 . | . 7 9

   The first empty cell is:

       (0, 2)

       board[0][2] = '.'

7. DOWNWARD JOURNEY

   CALL 1:

       solve(board)

       Find first empty cell:

           (0, 2)

       Try digit '1'.

       Row 0:
           5, 3, ., ., 7, ., ., ., .

           1 is absent.

       Column 2:
           ., ., 8, ., ., ., ., ., .

           1 is absent.

       Top-left 3 x 3 box:
           5 3 .
           6 . .
           . 9 8

           1 is absent.

       Digit '1' is safe.

   CHOOSE:

       board[0][2] = '1'

       Board begins:

           5 3 1 . 7 . . . .
           6 . . 1 9 5 . . .
           . 9 8 . . . . 6 .

   EXPLORE:

       solve(board)

   CALL 2:

       Find next empty cell:

           (0, 3)

       Try digits from '1' to '9'.

       Digits already present in row,
       column or box are rejected.

       A valid digit is placed and
       recursion continues.

       This process repeats until either:

           A complete board is found.

       OR

           A cell has no valid digit.

8. BACKTRACKING JOURNEY

   Suppose a chosen digit leads to
   a later cell where no digit is valid.

       solve(board) returns false.

   The previous call receives false.

   UNDO:

       board[row][col] = '.';

   The previous cell is restored.

   The loop tries its next digit.

   This process continues until a
   valid complete configuration is found
   or all choices are exhausted.

9. SUCCESSFUL RETURN JOURNEY

   When every cell has been filled
   consistently:

       solve(board) returns true.

   Every previous recursive call
   receives true.

   Because of:

       if (solve(board))
       {
           return true;
       }

   No successful placement is undone.

   The completed board remains intact.

10. FINAL OUTPUT

       5 3 4 6 7 8 9 1 2
       6 7 2 1 9 5 3 4 8
       1 9 8 3 4 2 5 6 7
       8 5 9 7 6 1 4 2 3
       4 2 6 8 5 3 7 9 1
       7 1 3 9 2 4 8 5 6
       9 6 1 5 3 7 2 8 4
       2 8 7 4 1 9 6 3 5
       3 4 5 2 8 6 1 7 9

11. TIME COMPLEXITY

    Let:

        E = number of initially empty cells.

    Each empty cell can have at most
    9 candidate digits.

    A loose search-tree upper bound is:

        O(9^E)

    Each recursive call:

        Finds an empty cell by scanning
        at most 81 board positions.

        Checks at most 9 cells in the row,
        9 cells in the column and 9 cells
        in the 3 x 3 box for each digit.

    Since Sudoku board dimensions are fixed,
    these operations are constant-sized.

    More explicitly:

        O(81 * 9 * 9^E)

    Simplified:

        O(9^E)

    This is a loose worst-case upper bound.
    Constraint checking usually prunes
    many branches.

12. AUXILIARY SPACE COMPLEXITY

    Maximum recursion depth:

        O(E)

    Each recursive call uses O(1)
    additional local space.

    Total auxiliary space:

        O(E)

    The input board is modified in-place.

13. OUTPUT SPACE COMPLEXITY

    The board is modified in-place.

    No separate collection of solutions
    is returned.

    Additional output storage:

        O(1)

    The board itself occupies O(81) space,
    which is fixed for standard Sudoku.

14. IMPORTANT OBSERVATIONS

    1. We search for the next empty cell.

    2. We try digits from '1' to '9'.

    3. A digit must satisfy three constraints.

    4. Row validation prevents repeated
       digits in a row.

    5. Column validation prevents repeated
       digits in a column.

    6. Box validation prevents repeated
       digits in a 3 x 3 region.

    7. A valid digit is placed before
       making the recursive call.

    8. If recursion fails, the cell
       is restored to '.'.

    9. If recursion succeeds, we return
       true without undoing successful
       placements.

    10. This problem searches for one
        complete solution, not all solutions.

    11. The return type bool is essential
        for propagating success or failure.

    12. The 3 x 3 box starting coordinate
        is calculated using integer division.

    13. The board itself stores the
        current recursive state.

    14. The recursion depth is bounded
        by the number of initially empty cells.

    15. Invalid choices are rejected
        as early as possible.

    16. Constraint checking and backtracking
        work together to solve the puzzle.

========================================================
END OF THEORY
========================================================
*/
