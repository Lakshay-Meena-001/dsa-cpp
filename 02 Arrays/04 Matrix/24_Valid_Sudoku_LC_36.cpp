
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
24_Valid_Sudoku_LC_36.cpp

Pattern:
Matrix Validation

Approach:
Validate every row, every column, and every 3x3 box
independently using a seen array to detect duplicates.

Core Idea:
A digit from 1 to 9 must appear at most once in
each row, each column, and each 3x3 box.
Empty cells represented by '.' are ignored.

Time Complexity:
O(9 x 9) = O(1), because Sudoku has a fixed size.

Auxiliary Space:
O(1), because seen[] always contains 10 elements.

Learning:
1. Row Validation
2. Column Validation
3. 3x3 Box Traversal
4. Duplicate Detection using seen[]
*/

bool isValidSudoku(const vector<vector<char>> &board)
{
    /*
    Step 1: Validate board dimensions.

    A valid Sudoku board must contain exactly
    9 rows and 9 columns in every row.
    */

    if (board.size() != 9)
    {
        return false;
    }

    for (const auto &row : board)
    {
        if (row.size() != 9)
        {
            return false;
        }
    }

    /*
    Step 2: Validate every row.

    Create a fresh seen array for each row.
    Traverse all 9 cells and check whether
    a digit has already appeared in that row.
    */

    for (int i = 0; i < 9; i++)
    {
        bool seen[10] = {false};

        for (int j = 0; j < 9; j++)
        {
            char current = board[i][j];

            if (current == '.')
            {
                continue;
            }

            if (current < '1' || current > '9')
            {
                return false;
            }

            int number = current - '0';

            if (seen[number])
            {
                return false;
            }

            seen[number] = true;
        }
    }

    /*
    Step 3: Validate every column.

    Create a fresh seen array for each column.
    Traverse all 9 cells and detect duplicate digits.
    */

    for (int j = 0; j < 9; j++)
    {
        bool seen[10] = {false};

        for (int i = 0; i < 9; i++)
        {
            char current = board[i][j];

            if (current == '.')
            {
                continue;
            }

            int number = current - '0';

            if (seen[number])
            {
                return false;
            }

            seen[number] = true;
        }
    }

    /*
    Step 4: Validate all nine 3x3 boxes.

    boxRow and boxCol represent the starting
    coordinates of each 3x3 box.

    Their values increase by 3 to move
    from one box to the next.

    Inside each box, i and j traverse
    its 3 rows and 3 columns.
    */

    for (int boxRow = 0; boxRow < 9; boxRow += 3)
    {
        for (int boxCol = 0; boxCol < 9; boxCol += 3)
        {
            bool seen[10] = {false};

            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                {
                    char current = board[boxRow + i][boxCol + j];

                    if (current == '.')
                    {
                        continue;
                    }

                    int number = current - '0';

                    if (seen[number])
                    {
                        return false;
                    }

                    seen[number] = true;
                }
            }
        }
    }

    return true;
}

/*
Example:

Input:

5 3 . . 7 . . . .
6 . . 1 9 5 . . .
. 9 8 . . . . 6 .
8 . . . 6 . . . 3
4 . . 8 . 3 . . 1
7 . . . 2 . . . 6
. 6 . . . . 2 8 .
. . . 4 1 9 . . 5
. . . . 8 . . 7 9

Output:
True

Explanation:

All rows contain unique digits.
All columns contain unique digits.
All 3x3 boxes contain unique digits.
Therefore, the board is valid.
*/

/*
Dry Run:

Consider the first row:

5 3 . . 7 . . . .

Initially:
seen[1...9] = false

Read 5:
seen[5] is false.
Mark seen[5] = true.

Read 3:
seen[3] is false.
Mark seen[3] = true.

Read '.':
Ignore the empty cell.

Read 7:
seen[7] is false.
Mark seen[7] = true.

No duplicate is found.
Therefore, the first row is valid.

The same process is repeated for every row,
every column, and every 3x3 box.
*/

/*
Pattern Recognition:

Use this pattern when a matrix has independent
regions where duplicate values are not allowed.

Fast Recall:

1. Reset seen[] for every row.
2. Reset seen[] for every column.
3. Reset seen[] for every 3x3 box.
4. Return false immediately if a duplicate appears.


Complexity Analysis:

Row Validation:
9 x 9 = 81 operations.

Column Validation:
9 x 9 = 81 operations.

Box Validation:
9 x 9 = 81 operations.

Total:
243 operations.

Time Complexity:
O(9 x 9) = O(1) for fixed-size Sudoku.

Auxiliary Space:
O(1), because seen[10] has a fixed size.

The input board is passed by const reference,
so no additional board copy is created.


Edge Cases:

1. Empty board returns true.
2. Duplicate digit in a row returns false.
3. Duplicate digit in a column returns false.
4. Duplicate digit in a 3x3 box returns false.
5. Partially filled valid board returns true.
6. Invalid character returns false.
7. Incorrect board dimensions return false.


Common Mistakes:

1. Reusing seen[] without resetting it.
2. Checking rows but forgetting columns.
3. Checking rows and columns but forgetting 3x3 boxes.
4. Ignoring the '.' condition.
5. Using incorrect starting coordinates for 3x3 boxes.


Revision Notes:

1. Sudoku validation is a matrix constraint problem.
2. Every row, column, and box is checked independently.
3. seen[number] detects whether a digit has appeared.
4. boxRow and boxCol move between 3x3 boxes.
5. Return false immediately when a duplicate is detected.
6. Validation does not require solving or filling the board.
*/

int main()
{
    vector<vector<char>> board(9, vector<char>(9));

    /*
    Read all 81 Sudoku cells.
    Use '.' for empty cells.
    */

    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            cin >> board[i][j];
        }
    }

    cout << (isValidSudoku(board) ? "True" : "False") << '\n';

    return 0;
}
