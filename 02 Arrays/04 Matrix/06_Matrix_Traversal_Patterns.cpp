
#include <iostream>
#include <vector>
using namespace std;

/*
TOPIC: MATRIX TRAVERSAL PATTERNS

PATTERNS USED:
1. Boundary Traversal
2. Alternating Column Direction (Wave)
3. Alternating Row Direction (Zigzag)
4. Main Diagonal Traversal
5. Anti-Diagonal Traversal

CORE APPROACH:
Instead of visiting elements in normal row-wise or
column-wise order, follow a specific traversal path.

Different patterns require controlling:
- Starting position.
- Direction of movement.
- Loop boundaries.
- Direction-changing conditions.

*/

// Print the boundary elements of a matrix.

/*
ALGORITHM:

1. Handle single-row matrix separately.
   Print all elements from left to right.

2. Handle single-column matrix separately.
   Print all elements from top to bottom.

3. Print the top row:
   Left to Right.

4. Print the right column:
   Top to Bottom, excluding the already printed corner.

5. Print the bottom row:
   Right to Left, excluding the already printed corner.

6. Print the left column:
   Bottom to Top, excluding both corners.

PATTERN:
Boundary Traversal using four directional passes.

FAST RECALL:
Top    -> Left to Right
Right  -> Top to Bottom
Bottom -> Right to Left
Left   -> Bottom to Top

IMPORTANT:
Avoid printing corner elements twice.
Single-row and single-column matrices need special handling.
*/

void boundaryTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nBoundary Traversal:\n";

    // Handle a matrix containing only one row.
    if (rows == 1)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[0][j] << " ";
        }

        cout << '\n';
        return;
    }

    // Handle a matrix containing only one column.
    if (cols == 1)
    {
        for (int i = 0; i < rows; i++)
        {
            cout << matrix[i][0] << " ";
        }

        cout << '\n';
        return;
    }

    // 1. Print the top row from left to right.
    for (int j = 0; j < cols; j++)
    {
        cout << matrix[0][j] << " ";
    }

    // 2. Print the right column from top to bottom.
    // Start from row 1 to avoid repeating top-right corner.
    for (int i = 1; i < rows; i++)
    {
        cout << matrix[i][cols - 1] << " ";
    }

    // 3. Print the bottom row from right to left.
    // Start from cols - 2 to avoid repeating bottom-right corner.
    for (int j = cols - 2; j >= 0; j--)
    {
        cout << matrix[rows - 1][j] << " ";
    }

    // 4. Print the left column from bottom to top.
    // Exclude both corners because they are already printed.
    for (int i = rows - 2; i >= 1; i--)
    {
        cout << matrix[i][0] << " ";
    }

    cout << '\n';
}

/*
EXAMPLE:

Input:
    1  2  3  4
    5  6  7  8
    9 10 11 12

Traversal:
Top:
1 -> 2 -> 3 -> 4

Right:
8 -> 12

Bottom:
11 -> 10 -> 9

Left:
5

Output:
1 2 3 4 8 12 11 10 9 5

TIME COMPLEXITY: O(rows + cols)
WHY:
Only boundary elements are visited.
Total boundary elements = 2 * rows + 2 * cols - 4
for rows >= 2 and cols >= 2.

SPACE COMPLEXITY: O(1)
WHY:
Only loop variables are used.
*/

// Print matrix in wave form.

/*
ALGORITHM:

1. Traverse columns from left to right.
2. Check the current column index j.

3. If j is even:
   Traverse from top to bottom.
   i = 0 to rows - 1.

4. If j is odd:
   Traverse from bottom to top.
   i = rows - 1 to 0.

5. Move to the next column and alternate direction.

PATTERN:
Alternating Column Direction.

FAST RECALL:
Even column -> Top to Bottom.
Odd column  -> Bottom to Top.

CONDITION:
j % 2 == 0

IMPORTANT:
Direction depends on column index, not row index.
*/

void waveTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nWave Traversal:\n";

    for (int j = 0; j < cols; j++)
    {
        if (j % 2 == 0)
        {
            // Even column: Top to Bottom.
            for (int i = 0; i < rows; i++)
            {
                cout << matrix[i][j] << " ";
            }
        }
        else
        {
            // Odd column: Bottom to Top.
            for (int i = rows - 1; i >= 0; i--)
            {
                cout << matrix[i][j] << " ";
            }
        }
    }

    cout << '\n';
}

/*
EXAMPLE:

Input:
    1  2  3
    4  5  6
    7  8  9

Column 0 (even):
1 -> 4 -> 7

Column 1 (odd):
8 -> 5 -> 2

Column 2 (even):
3 -> 6 -> 9

Output:
1 4 7 8 5 2 3 6 9

TIME COMPLEXITY: O(rows * cols)
WHY:
Every matrix element is visited exactly once.

SPACE COMPLEXITY: O(1)
WHY:
Only loop variables and a condition are used.
*/

// Print matrix in zigzag form.

/*
ALGORITHM:

1. Traverse rows from top to bottom.
2. Check the current row index i.

3. If i is even:
   Traverse from left to right.
   j = 0 to cols - 1.

4. If i is odd:
   Traverse from right to left.
   j = cols - 1 to 0.

5. Move to the next row and alternate direction.

PATTERN:
Alternating Row Direction.

FAST RECALL:
Even row -> Left to Right.
Odd row  -> Right to Left.

CONDITION:
i % 2 == 0

IMPORTANT:
Direction depends on row index, not column index.
*/

void zigzagTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nZigzag Traversal:\n";

    for (int i = 0; i < rows; i++)
    {
        if (i % 2 == 0)
        {
            // Even row: Left to Right.
            for (int j = 0; j < cols; j++)
            {
                cout << matrix[i][j] << " ";
            }
        }
        else
        {
            // Odd row: Right to Left.
            for (int j = cols - 1; j >= 0; j--)
            {
                cout << matrix[i][j] << " ";
            }
        }
    }

    cout << '\n';
}

/*
EXAMPLE:

Input:
    1  2  3
    4  5  6
    7  8  9

Row 0 (even):
1 -> 2 -> 3

Row 1 (odd):
6 -> 5 -> 4

Row 2 (even):
7 -> 8 -> 9

Output:
1 2 3 6 5 4 7 8 9

TIME COMPLEXITY: O(rows * cols)
WHY:
Every matrix element is visited exactly once.

SPACE COMPLEXITY: O(1)
WHY:
Only loop variables and a condition are used.
*/

// Print the main diagonal of a square matrix.

/*
ALGORITHM:

1. Get the matrix size n.
2. Traverse i from 0 to n - 1.
3. Access matrix[i][i].
4. Print every diagonal element.

PATTERN:
Main Diagonal Observation.

FAST RECALL:
Main diagonal -> Row index = Column index.

Condition:
i == j

Access:
matrix[i][i]

IMPORTANT:
This implementation expects a square matrix.
*/

void mainDiagonalTraversal(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    cout << "\nMain Diagonal:\n";

    for (int i = 0; i < n; i++)
    {
        cout << matrix[i][i] << " ";
    }

    cout << '\n';
}

/*
EXAMPLE:

Input:
    1  2  3
    4  5  6
    7  8  9

Access:
matrix[0][0] = 1
matrix[1][1] = 5
matrix[2][2] = 9

Output:
1 5 9

TIME COMPLEXITY: O(n)
WHY:
Exactly n diagonal elements are visited.

SPACE COMPLEXITY: O(1)
WHY:
Only a loop variable is used.
*/

// Print the anti-diagonal of a square matrix.

/*
ALGORITHM:

1. Get the matrix size n.
2. Traverse i from 0 to n - 1.
3. Calculate column index = n - 1 - i.
4. Access matrix[i][n - 1 - i].
5. Print every anti-diagonal element.

PATTERN:
Anti-Diagonal Observation.

FAST RECALL:
Anti-diagonal -> Row index + Column index = n - 1.

Condition:
i + j == n - 1

Access:
matrix[i][n - 1 - i]

IMPORTANT:
Anti-diagonal is also commonly called secondary diagonal.
This implementation expects a square matrix.
*/

void antiDiagonalTraversal(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    cout << "\nAnti Diagonal:\n";

    for (int i = 0; i < n; i++)
    {
        cout << matrix[i][n - 1 - i] << " ";
    }

    cout << '\n';
}

/*
EXAMPLE:

Input:
    1  2  3
    4  5  6
    7  8  9

Access:
matrix[0][2] = 3
matrix[1][1] = 5
matrix[2][0] = 7

Output:
3 5 7

TIME COMPLEXITY: O(n)
WHY:
Exactly n diagonal elements are visited.

SPACE COMPLEXITY: O(1)
WHY:
Only a loop variable is used.
*/

int main()
{
    int rows, cols;

    cout << "Enter rows and columns: ";
    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    vector<vector<int>> matrix(rows, vector<int>(cols));

    cout << "Enter matrix:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    boundaryTraversal(matrix);
    waveTraversal(matrix);
    zigzagTraversal(matrix);

    if (rows == cols)
    {
        mainDiagonalTraversal(matrix);
        antiDiagonalTraversal(matrix);
    }
    else
    {
        cout << "\nDiagonal traversal requires a square matrix.\n";
    }

    return 0;
}

/*
REVISION NOTES

PATTERN RECOGNITION:

1. Boundary Traversal:
   Four directional passes.
   Top -> Right -> Bottom -> Left.

2. Wave Traversal:
   Fix column.
   Even column -> Top to Bottom.
   Odd column -> Bottom to Top.

3. Zigzag Traversal:
   Fix row.
   Even row -> Left to Right.
   Odd row -> Right to Left.

4. Main Diagonal:
   matrix[i][i].

5. Anti-Diagonal:
   matrix[i][n - 1 - i].

DRY RUN:

Example Matrix (3 x 3):

    1  2  3
    4  5  6
    7  8  9

BOUNDARY TRAVERSAL:

Step 1: Top row
1 -> 2 -> 3

Step 2: Right column
6 -> 9

Step 3: Bottom row
8 -> 7

Step 4: Left column
4

Result:
1 2 3 6 9 8 7 4

WAVE TRAVERSAL:

Column 0:
Even -> Top to Bottom
1 -> 4 -> 7

Column 1:
Odd -> Bottom to Top
8 -> 5 -> 2

Column 2:
Even -> Top to Bottom
3 -> 6 -> 9

Result:
1 4 7 8 5 2 3 6 9

ZIGZAG TRAVERSAL:

Row 0:
Even -> Left to Right
1 -> 2 -> 3

Row 1:
Odd -> Right to Left
6 -> 5 -> 4

Row 2:
Even -> Left to Right
7 -> 8 -> 9

Result:
1 2 3 6 5 4 7 8 9

MAIN DIAGONAL:

matrix[0][0] = 1
matrix[1][1] = 5
matrix[2][2] = 9

Result:
1 5 9

ANTI-DIAGONAL:

matrix[0][2] = 3
matrix[1][1] = 5
matrix[2][0] = 7

Result:
3 5 7

SAMPLE INPUT:

3 3
1 2 3
4 5 6
7 8 9

SAMPLE OUTPUT:

Boundary Traversal:
1 2 3 6 9 8 7 4

Wave Traversal:
1 4 7 8 5 2 3 6 9

Zigzag Traversal:
1 2 3 6 5 4 7 8 9

Main Diagonal:
1 5 9

Anti Diagonal:
3 5 7

TIME COMPLEXITY:

boundaryTraversal()       : O(rows + cols)
waveTraversal()           : O(rows * cols)
zigzagTraversal()         : O(rows * cols)
mainDiagonalTraversal()  : O(n)
antiDiagonalTraversal()  : O(n)

WHY:
Boundary traversal visits only boundary elements.
Wave and zigzag visit every matrix element.
Diagonal traversals visit exactly n elements.

SPACE COMPLEXITY:

O(1) Auxiliary Space per function.

WHY:
No additional matrix, array or data structure is created.
Only loop variables and conditions are used.

IMPORTANT OBSERVATIONS:

1. Boundary traversal must avoid duplicate corners.

2. A single-row matrix needs special handling.
   Otherwise, top and bottom traversal may repeat elements.

3. A single-column matrix also needs special handling.

4. Wave direction depends on column parity (j % 2).

5. Zigzag direction depends on row parity (i % 2).

6. Main diagonal uses equal row and column indices.

7. Anti-diagonal uses row + column = n - 1.

8. Main and anti-diagonal functions here are designed
   for square matrices.

9. Boundary, wave and zigzag work on rectangular matrices.

10. All these traversals use O(1) auxiliary space.
*/
