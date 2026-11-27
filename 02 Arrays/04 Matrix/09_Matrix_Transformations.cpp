
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
    Topic   : Matrix Transformations
    File    : 09_Matrix_Transformations.cpp

    Concepts:
    1. Transpose Matrix
    2. Horizontal Flip
    3. Vertical Flip
    4. Rotate 90 Degrees Clockwise
    5. Rotate 90 Degrees Anti-Clockwise
    6. Rotate 180 Degrees

    Pattern:
    Coordinate Transformation + In-place Modification

    Fast Recall:

    Transpose:
    matrix[i][j] <-> matrix[j][i]

    Horizontal Flip:
    Reverse every row.

    Vertical Flip:
    Reverse order of rows.

    90 Degree Clockwise:
    Transpose + Horizontal Flip.

    90 Degree Anti-Clockwise:
    Transpose + Vertical Flip.

    180 Degree:
    Horizontal Flip + Vertical Flip.

    Important:
    All transformation functions below require
    a non-empty square matrix.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Iterate through every row.
    2. Print every element in that row.
    3. Move to the next line after each row.

    Pattern:
    Nested Loop Traversal.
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

    cout << '\n';
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    1 2 3
    4 5 6
    7 8 9

    Time Complexity: O(n²)
    Every matrix element is printed once.

    Auxiliary Space: O(1)
    No additional data structure is used.
*/

/*
    Function: transpose()

    Algorithm:
    1. Traverse the upper triangle of the matrix.
    2. Swap matrix[i][j] with matrix[j][i].
    3. Start inner loop from i + 1.
    4. Continue until the complete upper triangle
       has been processed.

    Coordinate Mapping:
    (i, j) -> (j, i)

    Pattern:
    In-place Coordinate Transformation.

    Fast Recall:
    Transpose = Swap across main diagonal.

    Important:
    Inner loop starts from i + 1 because:
    - Diagonal elements remain unchanged.
    - Lower triangle is already handled by swapping.
    - Starting from 0 would cause double swapping.

    Requirement:
    Square matrix.
*/
void transpose(vector<vector<int>> &matrix)
{
    int n = matrix.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            swap(matrix[i][j], matrix[j][i]);
        }
    }
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    1 4 7
    2 5 8
    3 6 9

    Explanation:

    matrix[0][1] = 2 swaps with matrix[1][0] = 4.
    matrix[0][2] = 3 swaps with matrix[2][0] = 7.
    matrix[1][2] = 6 swaps with matrix[2][1] = 8.

    Time Complexity: O(n²)
    Approximately n(n-1)/2 swaps are performed.

    Auxiliary Space: O(1)
    Transformation happens inside the original matrix.
*/

/*
    Function: horizontalFlip()

    Algorithm:
    1. Start top at 0.
    2. Start bottom at n - 1.
    3. Swap complete top and bottom rows.
    4. Move top downward and bottom upward.
    5. Stop when both pointers meet.

    Coordinate Mapping:
    (i, j) -> (i, n - 1 - j)

    Pattern:
    Two Pointers + Row Reversal.

    Fast Recall:
    Horizontal Flip = Reverse every row.

    Visual Meaning:
    Left side becomes right side.
    Right side becomes left side.

    Requirement:
    Square matrix.
*/
void horizontalFlip(vector<vector<int>> &matrix)
{
    for (auto &row : matrix)
    {
        reverse(row.begin(), row.end());
    }
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    3 2 1
    6 5 4
    9 8 7

    Explanation:

    First row: 1 2 3 -> 3 2 1
    Second row: 4 5 6 -> 6 5 4
    Third row: 7 8 9 -> 9 8 7

    Time Complexity: O(n²)
    Each of n rows contains n elements to reverse.

    Auxiliary Space: O(1)
    std::reverse performs in-place reversal.
*/

/*
    Function: verticalFlip()

    Algorithm:
    1. Initialize top = 0.
    2. Initialize bottom = n - 1.
    3. Swap complete top and bottom rows.
    4. Increment top and decrement bottom.
    5. Stop when top is no longer smaller than bottom.

    Coordinate Mapping:
    (i, j) -> (n - 1 - i, j)

    Pattern:
    Two Pointers + Row Swapping.

    Fast Recall:
    Vertical Flip = Reverse order of rows.

    Visual Meaning:
    Top becomes bottom.
    Bottom becomes top.

    Requirement:
    Square matrix.
*/
void verticalFlip(vector<vector<int>> &matrix)
{
    int top = 0;
    int bottom = matrix.size() - 1;

    while (top < bottom)
    {
        swap(matrix[top], matrix[bottom]);

        top++;
        bottom--;
    }
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    7 8 9
    4 5 6
    1 2 3

    Explanation:

    Row 0 swaps with row 2.
    Row 1 remains unchanged.

    Time Complexity: O(n)
    n/2 row swaps are performed.
    std::vector::swap is O(1) with the standard allocator.

    Auxiliary Space: O(1)
    No additional matrix is created.
*/

/*
    Function: rotate90Clockwise()

    Algorithm:
    1. Transpose the matrix.
    2. Reverse every row.

    Coordinate Mapping:
    (i, j) -> (j, n - 1 - i)

    Pattern:
    Composition of Transformations.

    Fast Recall:
    Clockwise = Transpose + Reverse Every Row.

    Example intuition:
    First transpose changes rows into columns.
    Reversing every row gives the clockwise orientation.

    Requirement:
    Square matrix.
*/
void rotate90Clockwise(vector<vector<int>> &matrix)
{
    transpose(matrix);
    horizontalFlip(matrix);
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    7 4 1
    8 5 2
    9 6 3

    Explanation:

    After transpose:
    1 4 7
    2 5 8
    3 6 9

    After horizontal flip:
    7 4 1
    8 5 2
    9 6 3

    Time Complexity: O(n²)
    Transpose and horizontal flip each take O(n²).
    O(n²) + O(n²) = O(n²).

    Auxiliary Space: O(1)
    Both transformations modify the original matrix.
*/

/*
    Function: rotate90AntiClockwise()

    Algorithm:
    1. Transpose the matrix.
    2. Reverse the order of rows.

    Coordinate Mapping:
    (i, j) -> (n - 1 - j, i)

    Pattern:
    Composition of Transformations.

    Fast Recall:
    Anti-Clockwise = Transpose + Reverse Row Order.

    Important:
    Vertical flip reverses the order of rows.
    It does not reverse elements inside individual rows.

    Requirement:
    Square matrix.
*/
void rotate90AntiClockwise(vector<vector<int>> &matrix)
{
    transpose(matrix);
    verticalFlip(matrix);
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    3 6 9
    2 5 8
    1 4 7

    Explanation:

    After transpose:
    1 4 7
    2 5 8
    3 6 9

    After vertical flip:
    3 6 9
    2 5 8
    1 4 7

    Time Complexity: O(n²)
    Transpose takes O(n²).
    Reversing row order takes O(n).

    Overall: O(n²).

    Auxiliary Space: O(1)
    Both operations modify the original matrix.
*/

/*
    Function: rotate180()

    Algorithm:
    1. Reverse every row.
    2. Reverse the order of rows.

    Coordinate Mapping:
    (i, j) -> (n - 1 - i, n - 1 - j)

    Pattern:
    Two Independent Flips.

    Fast Recall:
    180 Degree Rotation =
    Horizontal Flip + Vertical Flip.

    Alternative:
    Reverse the entire flattened sequence of elements,
    but that requires a different implementation.

    Requirement:
    Square matrix.
*/
void rotate180(vector<vector<int>> &matrix)
{
    horizontalFlip(matrix);
    verticalFlip(matrix);
}

/*
    Example:

    Input:
    1 2 3
    4 5 6
    7 8 9

    Output:
    9 8 7
    6 5 4
    3 2 1

    Explanation:

    After horizontal flip:
    3 2 1
    6 5 4
    9 8 7

    After vertical flip:
    9 8 7
    6 5 4
    3 2 1

    Time Complexity: O(n²)
    Horizontal flip takes O(n²).
    Vertical flip takes O(n).

    Overall: O(n²).

    Auxiliary Space: O(1)
    Both operations modify the original matrix.
*/

int main()
{
    int n;

    cout << "Enter size of square matrix: ";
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

    cout << "\nOriginal Matrix:\n";
    printMatrix(matrix);

    /*
        Every operation receives an independent copy.
        Therefore, one transformation does not affect
        the input of another transformation.
    */

    auto transposeMatrix = matrix;
    transpose(transposeMatrix);

    cout << "Transpose:\n";
    printMatrix(transposeMatrix);

    auto horizontalMatrix = matrix;
    horizontalFlip(horizontalMatrix);

    cout << "Horizontal Flip:\n";
    printMatrix(horizontalMatrix);

    auto verticalMatrix = matrix;
    verticalFlip(verticalMatrix);

    cout << "Vertical Flip:\n";
    printMatrix(verticalMatrix);

    auto clockwiseMatrix = matrix;
    rotate90Clockwise(clockwiseMatrix);

    cout << "Rotate 90 Degrees Clockwise:\n";
    printMatrix(clockwiseMatrix);

    auto antiClockwiseMatrix = matrix;
    rotate90AntiClockwise(antiClockwiseMatrix);

    cout << "Rotate 90 Degrees Anti-Clockwise:\n";
    printMatrix(antiClockwiseMatrix);

    auto rotated180Matrix = matrix;
    rotate180(rotated180Matrix);

    cout << "Rotate 180 Degrees:\n";
    printMatrix(rotated180Matrix);

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Transpose a matrix.
    - Flip or mirror a matrix.
    - Rotate matrix by 90 or 180 degrees.
    - Change element positions using coordinates.

    Think:
    Coordinate Transformation.

    2. COORDINATE MAPPING

    Assume an n x n matrix and original position (i, j).

    Transpose:
    (i, j) -> (j, i)

    Horizontal Flip:
    (i, j) -> (i, n - 1 - j)

    Vertical Flip:
    (i, j) -> (n - 1 - i, j)

    Clockwise 90:
    (i, j) -> (j, n - 1 - i)

    Anti-Clockwise 90:
    (i, j) -> (n - 1 - j, i)

    Rotation 180:
    (i, j) -> (n - 1 - i, n - 1 - j)

    3. ROTATION FORMULAS

    Clockwise 90:
    Transpose + Horizontal Flip.

    Anti-Clockwise 90:
    Transpose + Vertical Flip.

    Rotation 180:
    Horizontal Flip + Vertical Flip.

    4. DRY RUN: CLOCKWISE ROTATION

    Original:
    1 2 3
    4 5 6
    7 8 9

    Step 1: Transpose.

    Swap matrix[0][1] and matrix[1][0]:
    Swap 2 and 4.

    Swap matrix[0][2] and matrix[2][0]:
    Swap 3 and 7.

    Swap matrix[1][2] and matrix[2][1]:
    Swap 6 and 8.

    Result:
    1 4 7
    2 5 8
    3 6 9

    Step 2: Reverse every row.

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

    5. COMPLETE SAMPLE INPUT

    Input:
    3
    1 2 3
    4 5 6
    7 8 9

    Output:

    Original Matrix:
    1 2 3
    4 5 6
    7 8 9

    Transpose:
    1 4 7
    2 5 8
    3 6 9

    Horizontal Flip:
    3 2 1
    6 5 4
    9 8 7

    Vertical Flip:
    7 8 9
    4 5 6
    1 2 3

    Rotate 90 Degrees Clockwise:
    7 4 1
    8 5 2
    9 6 3

    Rotate 90 Degrees Anti-Clockwise:
    3 6 9
    2 5 8
    1 4 7

    Rotate 180 Degrees:
    9 8 7
    6 5 4
    3 2 1

    6. COMPLEXITY SUMMARY

    Function                  Time       Auxiliary Space

    printMatrix               O(n²)      O(1)
    transpose                 O(n²)      O(1)
    horizontalFlip            O(n²)      O(1)
    verticalFlip              O(n)       O(1)
    rotate90Clockwise         O(n²)      O(1)
    rotate90AntiClockwise     O(n²)      O(1)
    rotate180                 O(n²)      O(1)

    Important:
    The main() function creates matrix copies for
    independent demonstrations.

    Each copy requires O(n²) storage.
    Therefore, the complete demonstration program
    uses O(n²) additional storage for these copies.

    Individual transformation functions remain O(1)
    auxiliary space.

    7. COMMON MISTAKES

    1. Transposing both upper and lower triangles.
    2. Confusing horizontal and vertical flips.
    3. Reversing columns instead of rows for clockwise
       rotation after transpose.
    4. Forgetting that in-place rotation requires
       a square matrix for this approach.
    5. Modifying the original matrix before making
       independent copies for demonstrations.
    6. Assuming every transformation requires
       a new matrix.

    Final Recall:

    Transpose = Swap across diagonal.
    Horizontal = Reverse each row.
    Vertical = Reverse row order.
    Clockwise = Transpose + Horizontal.
    Anti-Clockwise = Transpose + Vertical.
    180 Degrees = Horizontal + Vertical.
*/
