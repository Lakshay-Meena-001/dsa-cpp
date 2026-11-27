
#include <iostream>
#include <vector>
using namespace std;

/*
PATTERN USED:
Matrix Traversal using Nested Loops.

CORE CONCEPT:
- matrix[i][j] accesses an element.
- i represents the row index.
- j represents the column index.
- Outer loop controls the first dimension.
- Inner loop controls the second dimension.

APPROACH:
Visit matrix elements by changing loop order and direction.
No additional data structure is required.
*/

// Print all matrix elements in their original 2D format.

/*
ALGORITHM:
1. Start from the first row.
2. Traverse every column of the current row.
3. Print a newline after completing each row.
4. Repeat until all rows are printed.

PATTERN:
Row-wise traversal.
*/

void printMatrix(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nMatrix:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i][j] << " ";
        }

        cout << '\n';
    }
}

// Traverse the matrix from left to right, row by row.

/*
ALGORITHM:
1. Fix the current row using i.
2. Move through all columns using j.
3. Print each element.
4. Move to the next row after completing the current row.

PATTERN:
Row-wise traversal.

FAST RECALL:
i = outer loop (rows)
j = inner loop (columns)

Direction: Left to Right, Top to Bottom.
*/

void rowWiseTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nRow Wise Traversal:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i][j] << " ";
        }
    }

    cout << '\n';
}

// Traverse the matrix column by column, from top to bottom.

/*
ALGORITHM:
1. Fix the current column using j.
2. Move through all rows using i.
3. Print each element.
4. Move to the next column after completing the current column.

PATTERN:
Column-wise traversal.

FAST RECALL:
j = outer loop (columns)
i = inner loop (rows)

Direction: Top to Bottom, Left to Right.
*/

void columnWiseTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nColumn Wise Traversal:\n";

    for (int j = 0; j < cols; j++)
    {
        for (int i = 0; i < rows; i++)
        {
            cout << matrix[i][j] << " ";
        }
    }

    cout << '\n';
}

// Traverse every row from right to left.

/*
ALGORITHM:
1. Fix the current row using i.
2. Start from the last column (cols - 1).
3. Decrease j until it reaches 0.
4. Move to the next row and repeat.

PATTERN:
Reverse row-wise traversal.

FAST RECALL:
i = outer loop (rows)
j = cols - 1 to 0

Direction: Right to Left, Top to Bottom.
*/

void reverseRowTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nReverse Row Traversal:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = cols - 1; j >= 0; j--)
        {
            cout << matrix[i][j] << " ";
        }
    }

    cout << '\n';
}

// Traverse every column from bottom to top.

/*
ALGORITHM:
1. Fix the current column using j.
2. Start from the last row (rows - 1).
3. Decrease i until it reaches 0.
4. Move to the next column and repeat.

PATTERN:
Reverse column-wise traversal.

FAST RECALL:
j = outer loop (columns)
i = rows - 1 to 0

Direction: Bottom to Top, Left to Right.
*/

void reverseColumnTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nReverse Column Traversal:\n";

    for (int j = 0; j < cols; j++)
    {
        for (int i = rows - 1; i >= 0; i--)
        {
            cout << matrix[i][j] << " ";
        }
    }

    cout << '\n';
}

int main()
{
    int rows, cols;

    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    vector<vector<int>> matrix(rows, vector<int>(cols));

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    printMatrix(matrix);
    rowWiseTraversal(matrix);
    columnWiseTraversal(matrix);
    reverseRowTraversal(matrix);
    reverseColumnTraversal(matrix);

    return 0;
}

/*
REVISION NOTES

PATTERNS AND FAST RECALL:

1. Row-wise:
   i = 0 to rows - 1
   j = 0 to cols - 1

2. Column-wise:
   j = 0 to cols - 1
   i = 0 to rows - 1

3. Reverse Row:
   i = 0 to rows - 1
   j = cols - 1 to 0

4. Reverse Column:
   j = 0 to cols - 1
   i = rows - 1 to 0

DRY RUN:

Example matrix (3 x 2):

    1  2
    3  4
    5  6

ROW-WISE:
(i,j)       Element
(0,0)          1
(0,1)          2
(1,0)          3
(1,1)          4
(2,0)          5
(2,1)          6

Output: 1 2 3 4 5 6

COLUMN-WISE:
(j,i)       Element
(0,0)          1
(0,1)          3
(0,2)          5
(1,0)          2
(1,1)          4
(1,2)          6

Output: 1 3 5 2 4 6

REVERSE ROW:
Output: 2 1 4 3 6 5

REVERSE COLUMN:
Output: 5 3 1 6 4 2

TIME COMPLEXITY:

printMatrix()           : O(rows * cols)
rowWiseTraversal()      : O(rows * cols)
columnWiseTraversal()   : O(rows * cols)
reverseRowTraversal()   : O(rows * cols)
reverseColumnTraversal(): O(rows * cols)

WHY:
Every function visits all rows and columns exactly once.
Total elements = rows * cols.

SPACE COMPLEXITY:

O(1) auxiliary space per function.

WHY:
Only a fixed number of variables are used.
No additional matrix or data structure is created.

IMPORTANT OBSERVATIONS:

1. matrix[i][j] means row first, column second.
2. Row-wise and column-wise differ by loop order.
3. Reverse traversal changes the starting index
   and decrement condition.
4. Always use cols for column boundaries and
   rows for row boundaries.
5. This implementation assumes a non-empty,
   rectangular matrix.
*/
