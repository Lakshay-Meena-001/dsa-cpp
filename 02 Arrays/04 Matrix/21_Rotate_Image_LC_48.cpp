
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
    Problem: Rotate Image
    LeetCode: 48

    Pattern:
    Matrix Transformation

    Core Idea:

    Rotate the matrix 90 degrees clockwise
    without creating another matrix.

    Two Steps:

    Step 1: Transpose the matrix.
    Step 2: Reverse every row.

    Transpose:
    matrix[i][j] <-> matrix[j][i]

    Fast Recall:
    90° Clockwise = Transpose + Reverse Every Row

    Time Complexity: O(n²)
    Auxiliary Space: O(1)
*/

/*
    Function: rotate()

    Algorithm:

    Step 1:
    Get matrix size n.

    Step 2: Transpose the matrix.

    Traverse upper triangular portion:
    i = 0 to n-1
    j = i+1 to n-1

    Swap:
    matrix[i][j] and matrix[j][i]

    Why j = i+1?

    We only need to swap elements above
    the main diagonal with corresponding
    elements below it.

    Step 3: Reverse every row.

    Use:
    reverse(matrix[i].begin(), matrix[i].end());

    Step 4:
    Matrix is now rotated 90 degrees clockwise.

    Important:
    This operation modifies the original matrix.
    No additional matrix is created.
*/
void rotate(vector<vector<int>> &matrix)
{
    int n = matrix.size();

    if (n == 0)
    {
        return;
    }

    // Step 1: Transpose the matrix.
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

    // Step 2: Reverse every row.
    for (int i = 0; i < n; i++)
    {
        reverse(matrix[i].begin(), matrix[i].end());
    }
}

/*
    Example 1:

    Input:
    3
    1 2 3
    4 5 6
    7 8 9

    After Transpose:

    1 4 7
    2 5 8
    3 6 9

    After Reversing Every Row:

    7 4 1
    8 5 2
    9 6 3

    Output:
    7 4 1
    8 5 2
    9 6 3

    Time Complexity: O(n²)
    Transpose visits n*(n-1)/2 pairs.
    Reversing all rows takes O(n²).

    Auxiliary Space: O(1)
    Only swaps and a few variables are used.
*/

int main()
{
    int n;

    cout << "Enter matrix size: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid matrix size.\n";
        return 0;
    }

    vector<vector<int>> matrix(n, vector<int>(n));

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> matrix[i][j];
        }
    }

    rotate(matrix);

    cout << "\nRotated Matrix:\n";

    for (const auto &row : matrix)
    {
        for (int value : row)
        {
            cout << value << " ";
        }

        cout << '\n';
    }

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Rotate a square matrix by 90 degrees clockwise.
    - Modify the matrix in-place.
    - Avoid creating another matrix.

    Think:
    Transpose + Reverse Every Row.

    2. TRANSPOSE

    Formula:

    matrix[i][j] <-> matrix[j][i]

    Rows become columns.
    Columns become rows.

    Example:

    Before:

    1 2 3
    4 5 6
    7 8 9

    After Transpose:

    1 4 7
    2 5 8
    3 6 9

    3. WHY j = i + 1?

    Main diagonal elements do not need swapping.

    We swap only upper triangular elements
    with their corresponding lower triangular elements.

    Example:

    Swap:
    matrix[0][1] with matrix[1][0]
    matrix[0][2] with matrix[2][0]
    matrix[1][2] with matrix[2][1]

    This avoids swapping the same pair twice.

    4. WHY REVERSE EVERY ROW?

    After transpose:

    1 4 7
    2 5 8
    3 6 9

    Reverse each row:

    7 4 1
    8 5 2
    9 6 3

    This produces clockwise rotation.

    5. DRY RUN

    Original:

    1 2 3
    4 5 6
    7 8 9

    Transpose:

    Swap (0,1) and (1,0):
    2 and 4

    Swap (0,2) and (2,0):
    3 and 7

    Swap (1,2) and (2,1):
    6 and 8

    Result:

    1 4 7
    2 5 8
    3 6 9

    Reverse rows:

    Row 0:
    1 4 7 -> 7 4 1

    Row 1:
    2 5 8 -> 8 5 2

    Row 2:
    3 6 9 -> 9 6 3

    Final:

    7 4 1
    8 5 2
    9 6 3

    6. COMPLEXITY

    Transpose:
    O(n²)

    Reverse rows:
    O(n²)

    Total Time:
    O(n²)

    Auxiliary Space:
    O(1)

    7. IMPORTANT OBSERVATIONS

    1. This in-place approach requires a square matrix.
    2. Original matrix is modified.
    3. No result matrix is created.
    4. Main diagonal elements remain unchanged during transpose.
    5. Each off-diagonal pair is swapped exactly once.

    8. COMMON MISTAKES

    1. Starting j from 0 instead of i+1.
    2. Reversing columns instead of rows.
    3. Reversing rows before transposing.
    4. Confusing clockwise and anti-clockwise rotation.
    5. Trying this in-place method on a rectangular matrix.

    Final Recall:

    Clockwise 90°:
    Transpose + Reverse Every Row.

    Anti-clockwise 90°:
    Transpose + Reverse Every Column.

    Core Pattern:
    Matrix Transformation.
*/
