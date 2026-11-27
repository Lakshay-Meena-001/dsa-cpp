
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem: Set Matrix Zeroes
    LeetCode: 73

    Pattern:
    Matrix Marking + In-place Modification

    Problem Requirement:

    If any cell contains 0:
    Make its entire row and column zero.

    Important:
    We must use original zero positions.
    Newly created zeros must not trigger additional
    row or column modifications.

    Two Approaches:

    1. Row and Column Marker Arrays.
    2. First Row and First Column as Markers.

    Approach 1:
    Time: O(rows * cols)
    Auxiliary Space: O(rows + cols)

    Approach 2:
    Time: O(rows * cols)
    Auxiliary Space: O(1)
*/

/*
    APPROACH 1: EXTRA SPACE

    Function: setZeroesExtraSpace()

    Algorithm:

    Step 1:
    Create two marker arrays:

    zeroRow[rows]
    zeroCol[cols]

    Initially all values are false.

    Step 2:
    Traverse the original matrix.

    Whenever matrix[i][j] == 0:

    zeroRow[i] = true
    zeroCol[j] = true

    Step 3:
    Traverse the matrix again.

    If:
    zeroRow[i] == true OR zeroCol[j] == true

    Make:
    matrix[i][j] = 0

    Step 4:
    Return after modifying the matrix.

    Important:
    Detection and modification happen in separate passes.
    This prevents newly created zeros from affecting
    the original zero detection.

    Time Complexity: O(rows * cols)
    Auxiliary Space: O(rows + cols)
*/
void setZeroesExtraSpace(vector<vector<int>> &matrix)
{
    int rows = matrix.size();

    if (rows == 0)
    {
        return;
    }

    int cols = matrix[0].size();

    if (cols == 0)
    {
        return;
    }

    vector<bool> zeroRow(rows, false);
    vector<bool> zeroCol(cols, false);

    // Pass 1: Identify original zero positions.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix[i][j] == 0)
            {
                zeroRow[i] = true;
                zeroCol[j] = true;
            }
        }
    }

    // Pass 2: Make marked rows and columns zero.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (zeroRow[i] || zeroCol[j])
            {
                matrix[i][j] = 0;
            }
        }
    }
}

/*
    Example:

    Input:
    3 3
    1 1 1
    1 0 1
    1 1 1

    Output:
    1 0 1
    0 0 0
    1 0 1

    Explanation:

    Original zero is at (1,1).

    Therefore:
    Row 1 becomes zero.
    Column 1 becomes zero.

    Time: O(rows * cols)
    Auxiliary Space: O(rows + cols)
*/

/*
    APPROACH 2: OPTIMAL IN-PLACE

    Function: setZeroes()

    Algorithm:

    Step 1:
    Create a boolean variable:

    firstColZero = false

    It tracks whether the first column
    originally contains any zero.

    Step 2: Store Markers.

    Traverse the matrix.

    For every original zero at (i,j), where j > 0:

    matrix[i][0] = 0
    matrix[0][j] = 0

    First column is handled separately:

    If matrix[i][0] == 0:
    firstColZero = true

    Step 3: Update Inner Matrix.

    Traverse from (1,1).

    If:
    matrix[i][0] == 0 OR matrix[0][j] == 0

    Make:
    matrix[i][j] = 0

    Step 4: Handle First Row.

    If matrix[0][0] == 0:
    Make the entire first row zero.

    Step 5: Handle First Column.

    If firstColZero == true:
    Make the entire first column zero.

    Why separate handling?

    matrix[0][0] belongs to both the first row
    and first column.

    We need a separate boolean variable to remember
    the original first-column condition.

    Fast Recall:

    First row and first column act as marker arrays.
    Use one boolean for the first column.

    Time Complexity: O(rows * cols)
    Auxiliary Space: O(1)
*/
void setZeroes(vector<vector<int>> &matrix)
{
    int rows = matrix.size();

    if (rows == 0)
    {
        return;
    }

    int cols = matrix[0].size();

    if (cols == 0)
    {
        return;
    }

    // Track whether the original first column contains zero.
    bool firstColZero = false;

    // Pass 1: Store markers in first row and first column.
    for (int i = 0; i < rows; i++)
    {
        if (matrix[i][0] == 0)
        {
            firstColZero = true;
        }

        for (int j = 1; j < cols; j++)
        {
            if (matrix[i][j] == 0)
            {
                matrix[i][0] = 0;
                matrix[0][j] = 0;
            }
        }
    }

    // Pass 2: Update inner matrix using stored markers.
    for (int i = 1; i < rows; i++)
    {
        for (int j = 1; j < cols; j++)
        {
            if (matrix[i][0] == 0 || matrix[0][j] == 0)
            {
                matrix[i][j] = 0;
            }
        }
    }

    // Pass 3: Handle the first row.
    if (matrix[0][0] == 0)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix[0][j] = 0;
        }
    }

    // Pass 4: Handle the first column.
    if (firstColZero)
    {
        for (int i = 0; i < rows; i++)
        {
            matrix[i][0] = 0;
        }
    }
}

/*
    Example:

    Input:
    3 3
    1 1 1
    1 0 1
    1 1 1

    Output:
    1 0 1
    0 0 0
    1 0 1

    Explanation:

    Original zero at (1,1).

    Mark:
    matrix[1][0] = 0
    matrix[0][1] = 0

    These markers identify:
    Row 1 and Column 1.

    Inner matrix is updated using these markers.

    Time: O(rows * cols)
    Auxiliary Space: O(1)
*/

/*
    Function: printMatrix()

    Algorithm:
    Traverse every row and print its elements.

    Time: O(rows * cols)
    Auxiliary Space: O(1)
*/
void printMatrix(const vector<vector<int>> &matrix)
{
    for (const auto &row : matrix)
    {
        for (int value : row)
        {
            cout << value << " ";
        }

        cout << '\n';
    }
}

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

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    // Use the optimal O(1) auxiliary-space approach.
    setZeroes(matrix);

    cout << "\nModified Matrix:\n";
    printMatrix(matrix);

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Find special cells.
    - Mark their entire rows and columns.
    - Modify the matrix based on original values.

    Think:
    Matrix Marking.

    2. BETTER APPROACH

    Use two separate arrays:

    zeroRow[i]
    zeroCol[j]

    First identify all original zeros.
    Then modify the matrix.

    Time: O(rows * cols)
    Auxiliary Space: O(rows + cols)

    3. OPTIMAL APPROACH

    Reuse the first row and first column
    as marker arrays.

    matrix[i][0] = 0
    Means row i must become zero.

    matrix[0][j] = 0
    Means column j must become zero.

    firstColZero:
    Tracks whether the original first column
    must become zero.

    Time: O(rows * cols)
    Auxiliary Space: O(1)

    4. DRY RUN: OPTIMAL APPROACH

    Original Matrix:

    1 1 1
    1 0 1
    1 1 1

    Initially:
    firstColZero = false

    Pass 1: Markers

    At (1,1), value = 0.

    Set:
    matrix[1][0] = 0
    matrix[0][1] = 0

    Matrix becomes:

    1 0 1
    0 0 1
    1 1 1

    Pass 2: Update Inner Matrix

    At (1,1):
    Already zero.

    At (1,2):
    matrix[1][0] == 0
    So matrix[1][2] = 0.

    At (2,1):
    matrix[0][1] == 0
    So matrix[2][1] = 0.

    Matrix:

    1 0 1
    0 0 0
    1 0 1

    Pass 3: First Row

    matrix[0][0] != 0.

    No change.

    Pass 4: First Column

    firstColZero = false.

    No change.

    Final Matrix:

    1 0 1
    0 0 0
    1 0 1

    5. WHY firstColZero?

    First row and first column both use matrix[0][0]
    as their marker.

    But we cannot use this one cell to independently
    remember both conditions.

    Therefore:
    matrix[0][0] tracks the first row.
    firstColZero tracks the first column.

    6. WHY UPDATE INNER MATRIX FIRST?

    We must use the markers before destroying them.

    If we zero the first row or column too early,
    we may overwrite marker information.

    Therefore:
    Inner matrix first.
    First row next.
    First column last.

    7. IMPORTANT EDGE CASES

    1. No zeros: Matrix remains unchanged.
    2. One zero: Its complete row and column become zero.
    3. Zero in first row: First row becomes zero.
    4. Zero in first column: First column becomes zero.
    5. Zero at (0,0): Both first row and first column become zero.
    6. Single row or single column: Must work correctly.

    8. COMMON MISTAKES

    1. Modifying matrix immediately when a zero is found.
    2. Forgetting to track the original first column.
    3. Updating first row before using its markers.
    4. Updating first column before using its markers.
    5. Confusing row markers with column markers.

    Final Recall:

    Better:
    Two marker arrays.

    Optimal:
    First row + First column + One boolean.

    Core Pattern:
    Matrix Marking + In-place Modification.
*/
