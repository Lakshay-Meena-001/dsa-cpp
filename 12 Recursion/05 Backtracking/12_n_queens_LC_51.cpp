
/*
Question:
N-Queens (LeetCode 51)

Input:
An integer n representing the size of
an n x n chessboard.

Output:
All valid configurations of n queens
such that no two queens attack each other.

Approach:
1. Create an n x n board filled with '.'.
2. Place queens row by row.
3. For every row, try every column.
4. Check whether the current position is safe.
5. Check the same column above.
6. Check upper-left and upper-right diagonals.
7. If safe:
   Choose the position by placing 'Q'.
   Explore the next row recursively.
   Undo by restoring '.'.
8. When row == n, store the complete board.
9. Return all valid configurations.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution
{
private:
    int n;

    // Check whether placing a queen is safe
    bool isSafe(
        int row,
        int col,
        vector<string> &board)
    {
        // Step 1: Check same column above

        for (int i = row - 1; i >= 0; i--)
        {
            if (board[i][col] == 'Q')
            {
                return false;
            }
        }

        // Step 2: Check upper-left diagonal

        int i = row - 1;
        int j = col - 1;

        while (i >= 0 && j >= 0)
        {
            if (board[i][j] == 'Q')
            {
                return false;
            }

            i--;
            j--;
        }

        // Step 3: Check upper-right diagonal

        i = row - 1;
        j = col + 1;

        while (i >= 0 && j < n)
        {
            if (board[i][j] == 'Q')
            {
                return false;
            }

            i--;
            j++;
        }

        // No attacking queen found
        return true;
    }

    // Place queens row by row
    void solve(int row, vector<string> &board, vector<vector<string>> &result)
    {
        // Step 1: All queens have been placed
        if (row == n)
        {
            result.push_back(board);
            return;
        }

        // Step 2: Try every column in current row
        for (int col = 0; col < n; col++)
        {
            // Step 3: Check whether position is safe
            if (isSafe(row, col, board))
            {
                // Step 4: Choose
                board[row][col] = 'Q';

                // Step 5: Explore next row
                solve(row + 1, board, result);

                // Step 6: Undo
                board[row][col] = '.';
            }
        }
    }

public:
    vector<vector<string>> solveNQueens(int n)
    {
        this->n = n;

        vector<vector<string>> result;

        // Create an empty chessboard
        vector<string> board(
            n,
            string(n, '.'));

        // Start placing queens from row 0
        solve(
            0,
            board,
            result);

        return result;
    }
};

int main()
{
    int n = 4;

    Solution solution;

    vector<vector<string>> result =
        solution.solveNQueens(n);

    cout << "Total Solutions: "
         << result.size() << endl;

    for (int k = 0; k < result.size(); k++)
    {
        cout << "\nSolution " << k + 1 << ":" << endl;

        for (string &row : result[k])
        {
            cout << row << endl;
        }
    }

    return 0;
}

/*
THEORY AND COMPLETE DRY RUN

1. PATTERN USED

   Recursion + Backtracking + Constraint Checking

   We place queens one row at a time.

   Choose:
       Place a queen in a safe column.

   Explore:
       Recursively solve the next row.

   Undo:
       Remove the queen from the current position.

2. STATE DESIGN

   row:
       Current row in which a queen must be placed.

   col:
       Current column being considered.

   board:
       Current chessboard configuration.

   result:
       Stores all valid board configurations.

3. WHY ROW-BY-ROW?

   We need exactly n queens on an n x n board.

   There are n rows.

   We place exactly one queen in each row.

   Therefore:

       Same-row conflicts are automatically avoided.

   We only need to check:

       Same column.
       Upper-left diagonal.
       Upper-right diagonal.

   We do not need to check below the current row,
   because no queen has been placed there yet.

4. BASE CASE

   if (row == n)

       All n rows have been processed.

       Exactly n queens have been placed.

       Store the board in result.

       Return.

5. DRY RUN

   Input:

       n = 4

   Initial board:

       ....
       ....
       ....
       ....

   Start:

       solve(0)

6. DOWNWARD JOURNEY

   CALL 1:

       solve(0)

       Current row = 0.

       Try columns from 0 to 3.

   CHOOSE 1:

       Place Q at (0, 0).

       Board:

       Q...
       ....
       ....
       ....

       Explore:

           solve(1)

   CALL 2:

       solve(1)

       Try column 0:

           Same column contains Q.
           Unsafe.

       Try column 1:

           Upper-left diagonal contains Q.
           Unsafe.

       Try column 2:

           Safe.

   CHOOSE 2:

       Place Q at (1, 2).

       Board:

       Q...
       ..Q.
       ....
       ....

       Explore:

           solve(2)

   CALL 3:

       solve(2)

       Try column 0:

           Same column contains Q.
           Unsafe.

       Try column 1:

           Upper-right diagonal contains Q.
           Unsafe.

       Try column 2:

           Same column contains Q.
           Unsafe.

       Try column 3:

           Upper-left diagonal contains Q.
           Unsafe.

       No safe position in row 2.

       Return.

7. FIRST BACKTRACKING STEP

   Return to solve(1).

       Undo queen at (1, 2).

       Board:

       Q...
       ....
       ....
       ....

       Try column 3.

       Position is safe.

   CHOOSE:

       Place Q at (1, 3).

       Board:

       Q...
       ...Q
       ....
       ....

       Explore:

           solve(2)

   CALL 4:

       solve(2)

       Try column 0:

           Same column as first queen.
           Unsafe.

       Try column 1:

           Safe.

   CHOOSE:

       Place Q at (2, 1).

       Board:

       Q...
       ...Q
       .Q..
       ....

       Explore:

           solve(3)

   CALL 5:

       solve(3)

       Try column 0:

           Same column as first queen.
           Unsafe.

       Try column 1:

           Same column as third queen.
           Unsafe.

       Try column 2:

           Upper-left diagonal contains queen.
           Unsafe.

       Try column 3:

           Same column as second queen.
           Unsafe.

       No safe position.

       Return.

8. SECOND BACKTRACKING STEP

   Return to solve(2).

       Undo queen at (2, 1).

       Try column 2:

           Unsafe.

       Try column 3:

           Unsafe.

       No more choices.

       Return.

   Return to solve(1).

       Undo queen at (1, 3).

       No more columns.

       Return.

   Return to solve(0).

       Undo queen at (0, 0).

       Board becomes empty again.

9. NEXT FIRST-ROW CHOICE

   Back at solve(0).

       Try column 1.

       Place Q at (0, 1).

       Board:

       .Q..
       ....
       ....
       ....

       The recursion explores subsequent rows.

       The first complete solution found is:

       .Q..
       ...Q
       Q...
       ..Q.

       At row == 4:

           Store this board.

10. SECOND VALID SOLUTION

    After exploring all alternatives beginning
    with column 1, the algorithm tries column 2
    in the first row.

    The second complete solution is:

       ..Q.
       Q...
       ...Q
       .Q..

    It is stored in result.

11. FINAL OUTPUT

    Total Solutions: 2

    Solution 1:

       .Q..
       ...Q
       Q...
       ..Q.

    Solution 2:

       ..Q.
       Q...
       ...Q
       .Q..

12. COMPLETE RECURSION STRUCTURE

    solve(0)
       |
       |-- Try column 0
       |      |
       |      |-- Try row 1 choices
       |      |-- Try row 2 choices
       |      |-- Backtrack when no safe position
       |
       |-- Try column 1
       |      |
       |      |-- Explore possible positions
       |      |-- Find first valid configuration
       |      |-- Store solution
       |
       |-- Try column 2
       |      |
       |      |-- Explore possible positions
       |      |-- Find second valid configuration
       |      |-- Store solution
       |
       |-- Try column 3
              |
              |-- Explore remaining possibilities

13. TIME COMPLEXITY

    There are n rows.

    We place one queen in each row.

    Since no two queens can share a column,
    a complete candidate arrangement can be
    represented by a permutation of n columns.

    Maximum possible column arrangements:

        n!

    Each attempted placement checks safety
    by scanning at most O(n) cells.

    Therefore, a conventional upper bound is:

        O(n * n!)

    This is a loose upper bound.
    Diagonal and column conflicts prune
    many arrangements before completion.

14. AUXILIARY SPACE COMPLEXITY

    Chessboard:

        O(n * n)

    Recursion depth:

        O(n)

    isSafe uses constant extra space.

    Total auxiliary space:

        O(n^2)

    This excludes the returned solutions.

15. OUTPUT SPACE COMPLEXITY

    Let K be the number of valid solutions.

    Each solution contains n rows,
    each containing n characters.

    Therefore:

        O(K * n^2)

16. IMPORTANT OBSERVATIONS

    1. We place exactly one queen per row.

    2. Row-by-row placement eliminates
       same-row conflicts automatically.

    3. Only previous rows need to be checked.

    4. Three directions must be checked:
       same column, upper-left diagonal,
       upper-right diagonal.

    5. If a position is unsafe, we skip it.

    6. If a position is safe, we place a queen.

    7. We recursively solve the next row.

    8. We remove the queen after recursion returns.

    9. The board is mutable shared state.

    10. The result must store a copy of the board.

    11. We generate all valid configurations,
        not just the first one.

    12. The order of columns determines
        the order in which solutions are found.

    13. Backtracking explores alternatives
        when a partial configuration fails.

    14. Constraint checking prevents
        invalid configurations from growing.

    15. Row-by-row placement is a major
        optimization over blindly choosing
        arbitrary board cells.

    16. This problem demonstrates how a
        mathematical constraint can simplify
        the recursive state.

END OF THEORY
*/
