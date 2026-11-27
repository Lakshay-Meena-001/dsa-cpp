
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem: Toeplitz Matrix
    LeetCode: 766

    Pattern:
    Matrix Validation + Diagonal Comparison

    Core Idea:

    A matrix is Toeplitz if every diagonal
    from top-left to bottom-right contains
    the same elements.

    Example:

    1 2 3 4
    5 1 2 3
    9 5 1 2

    Diagonals:
    1 -> 1 -> 1
    2 -> 2 -> 2
    3 -> 3
    5 -> 5
    9

    Every diagonal has equal elements.

    Fast Recall:
    Current cell == Top-left neighbour.

    Time Complexity: O(rows * cols)
    Auxiliary Space: O(1)
*/

/*
    Function: isToeplitzMatrix()

    Algorithm:

    Step 1:
    Get the number of rows and columns.

    Step 2:
    Start traversal from index (1, 1).

    Why skip first row and first column?

    Their cells do not have a top-left neighbour.
    They act as starting elements of diagonals.

    Step 3:
    For every remaining cell, compare:

    matrix[i][j] == matrix[i-1][j-1]

    Step 4:
    If any comparison fails, return false.

    Step 5:
    If all comparisons pass, return true.

    Pattern:
    Diagonal Validation.

    Important:
    We only need to compare each cell with
    its immediate top-left neighbour.
    Comparing every complete diagonal separately
    is unnecessary.
*/
bool isToeplitzMatrix(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();

    if (rows == 0)
    {
        return false;
    }

    int cols = matrix[0].size();

    if (cols == 0)
    {
        return false;
    }

    // Start from second row and second column.
    for (int i = 1; i < rows; i++)
    {
        for (int j = 1; j < cols; j++)
        {
            // Compare current cell with its top-left neighbour.
            if (matrix[i][j] != matrix[i - 1][j - 1])
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example 1:

    Input:
    3 4
    1 2 3 4
    5 1 2 3
    9 5 1 2

    Output:
    True

    Explanation:

    matrix[1][1] = 1
    matrix[0][0] = 1

    matrix[1][2] = 2
    matrix[0][1] = 2

    matrix[1][3] = 3
    matrix[0][2] = 3

    matrix[2][1] = 5
    matrix[1][0] = 5

    matrix[2][2] = 1
    matrix[1][1] = 1

    matrix[2][3] = 2
    matrix[1][2] = 2

    Every comparison matches.

    Example 2:

    Input:
    3 3
    1 2 3
    4 1 5
    6 7 1

    Output:
    False

    Explanation:

    matrix[1][2] = 5
    matrix[0][1] = 2

    5 != 2

    Therefore, the matrix is not Toeplitz.

    Time Complexity: O(rows * cols)
    In the worst case, every cell except the
    first row and first column is checked.

    Auxiliary Space: O(1)
    Only a few variables are used.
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

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    bool result = isToeplitzMatrix(matrix);

    cout << (result ? "True" : "False") << '\n';

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Check whether diagonal elements follow a pattern.
    - Validate whether every diagonal has equal values.
    - Compare neighbouring diagonal cells.

    Think:
    Diagonal Validation.

    2. TOEPLITZ PROPERTY

    Every diagonal from top-left to bottom-right
    must contain identical values.

    Formula:

    matrix[i][j] == matrix[i-1][j-1]

    3. WHY START FROM (1, 1)?

    Consider:

    1 2 3
    4 1 2
    5 4 1

    First row and first column are the starting
    elements of different diagonals.

    They do not have a top-left neighbour.

    Therefore, start from:
    i = 1
    j = 1

    4. DRY RUN

    Matrix:

    1 2 3
    4 1 2
    5 4 1

    Initial:

    i = 1, j = 1

    Compare:
    matrix[1][1] == matrix[0][0]
    1 == 1
    Valid.

    Next:
    i = 1, j = 2

    Compare:
    matrix[1][2] == matrix[0][1]
    2 == 2
    Valid.

    Next:
    i = 2, j = 1

    Compare:
    matrix[2][1] == matrix[1][0]
    4 == 4
    Valid.

    Next:
    i = 2, j = 2

    Compare:
    matrix[2][2] == matrix[1][1]
    1 == 1
    Valid.

    All comparisons match.

    Result = true.

    5. DRY RUN WITH FAILURE

    Matrix:

    1 2 3
    4 1 5
    6 7 1

    At i = 1, j = 2:

    matrix[1][2] = 5
    matrix[0][1] = 2

    5 != 2

    Return false immediately.

    No need to check remaining cells.

    6. COMPLEXITY

    Time:
    O((rows - 1) * (cols - 1))
    = O(rows * cols)

    Auxiliary Space:
    O(1)

    Why?
    No additional matrix or data structure
    is created inside the validation function.

    7. IMPORTANT OBSERVATIONS

    1. Rectangular matrices are also supported.
    2. First row and first column are skipped.
    3. A single-row or single-column matrix is Toeplitz.
    4. One mismatch is enough to return false.
    5. The original matrix is not modified.
    6. We compare top-left neighbours, not
       top, bottom, left or right neighbours.

    8. COMMON MISTAKES

    1. Starting traversal from (0, 0).
    2. Accessing matrix[i-1][j-1] without
       checking the starting indices.
    3. Comparing only the main diagonal.
    4. Forgetting that rectangular matrices
       can also be Toeplitz.
    5. Checking equality with the wrong neighbour.

    Final Recall:

    Start from (1, 1).
    Compare every cell with its top-left neighbour.
    One mismatch means false.
    All matches mean true.

    Core Pattern:
    Matrix Traversal + Diagonal Validation.
*/
