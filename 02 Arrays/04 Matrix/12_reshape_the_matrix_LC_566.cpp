
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem : Reshape the Matrix
    LeetCode : 566

    Pattern:
    Coordinate Mapping + Linear Indexing

    Concepts:
    1. 2D to 1D Index Conversion
    2. 1D to 2D Index Conversion
    3. Matrix Reshaping
    4. Row-wise Traversal

    Core Idea:

    Original Matrix:
    rows x cols

    New Matrix:
    r x c

    Total number of elements must remain equal.

    Condition:
    rows * cols == r * c

    Coordinate Mapping:

    Original (i, j) to linear index:
    index = i * cols + j

    Linear index to new coordinates:
    newRow = index / c
    newCol = index % c

    Fast Recall:
    2D -> 1D:
    i * cols + j

    1D -> 2D:
    index / newCols
    index % newCols

    Time:
    O(rows * cols)

    Auxiliary Space:
    O(r * c) for the result matrix.
*/

/*
    Function: matrixReshape()

    Algorithm:

    Step 1:
    Get original matrix dimensions.

    Step 2:
    Validate the new dimensions.

    Step 3:
    Calculate total elements in both matrices.

    Step 4:
    If element counts differ, return original matrix.

    Step 5:
    Create result matrix of size r x c.

    Step 6:
    Traverse original matrix row by row.

    Step 7:
    Convert original coordinates into linear index.

    Step 8:
    Convert linear index into new coordinates.

    Step 9:
    Place the element at its new position.

    Step 10:
    Return reshaped matrix.

    Pattern:
    Coordinate Mapping + Simulation.

    Important:
    Original column count is used for 2D -> 1D.
    New column count is used for 1D -> 2D.
*/
vector<vector<int>> matrixReshape(
    const vector<vector<int>> &matrix,
    int r,
    int c)
{
    int rows = matrix.size();

    if (rows == 0 || r <= 0 || c <= 0)
    {
        return matrix;
    }

    int cols = matrix[0].size();

    if (cols == 0)
    {
        return matrix;
    }

    long long originalElements = 1LL * rows * cols;
    long long newElements = 1LL * r * c;

    if (originalElements != newElements)
    {
        return matrix;
    }

    vector<vector<int>> result(r, vector<int>(c));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int index = i * cols + j;

            int newRow = index / c;
            int newCol = index % c;

            result[newRow][newCol] = matrix[i][j];
        }
    }

    return result;
}

/*
    Example 1:

    Original Matrix:
    1 2
    3 4

    New Dimensions:
    r = 1, c = 4

    Output:
    1 2 3 4

    Explanation:

    Original coordinates and linear indices:

    matrix[0][0] = 1
    index = 0 * 2 + 0 = 0

    matrix[0][1] = 2
    index = 0 * 2 + 1 = 1

    matrix[1][0] = 3
    index = 1 * 2 + 0 = 2

    matrix[1][1] = 4
    index = 1 * 2 + 1 = 3

    New coordinates:

    index 0 -> (0, 0)
    index 1 -> (0, 1)
    index 2 -> (0, 2)
    index 3 -> (0, 3)

    Result:
    1 2 3 4

    Example 2:

    Original Matrix:
    1 2
    3 4

    New Dimensions:
    r = 2, c = 2

    Output:
    1 2
    3 4

    Explanation:
    Dimensions are unchanged, so the result
    contains the same arrangement.

    Example 3:

    Original Matrix:
    1 2
    3 4

    New Dimensions:
    r = 3, c = 2

    Output:
    1 2
    3 4

    Explanation:
    Original elements = 4
    Required elements = 6

    Reshape is impossible.
    Original matrix is returned.

    Time Complexity: O(rows * cols)
    Every original element is visited exactly once.

    Auxiliary Space: O(r * c)
    A new result matrix is created.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Iterate through each row.
    2. Print every element.
    3. Move to the next line.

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
}

/*
    Example:

    Input:
    1 2
    3 4

    Output:
    1 2
    3 4

    Time Complexity: O(rows * cols)
    Every element is printed once.

    Auxiliary Space: O(1)
    No additional data structure is used.
*/

int main()
{
    int rows, cols;

    cout << "Enter original rows and columns: ";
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

    int newRows, newCols;

    cout << "Enter new rows and columns: ";
    cin >> newRows >> newCols;

    vector<vector<int>> answer =
        matrixReshape(matrix, newRows, newCols);

    cout << "\nReshaped Matrix:\n";
    printMatrix(answer);

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If the problem asks:
    - Reshape a matrix.
    - Change matrix dimensions.
    - Preserve row-wise element order.
    - Convert between different matrix dimensions.

    Think:
    Coordinate Mapping + Linear Indexing.

    2. IMPORTANT FORMULAS

    2D -> 1D:

    index = i * cols + j

    Here cols means original matrix columns.

    1D -> 2D:

    newRow = index / newCols
    newCol = index % newCols

    Here newCols means target matrix columns.

    3. WHY DOES THE FORMULA WORK?

    Consider:

    1 2 3
    4 5 6

    Original columns = 3.

    Linear indices:

    1 -> index 0
    2 -> index 1
    3 -> index 2
    4 -> index 3
    5 -> index 4
    6 -> index 5

    Formula:

    index = i * cols + j

    For element 5:

    i = 1, j = 1, cols = 3

    index = 1 * 3 + 1
          = 4

    Now reshape into 3 x 2.

    newRow = 4 / 2 = 2
    newCol = 4 % 2 = 0

    Therefore:
    Element 5 moves to result[2][0].

    4. COMPLETE DRY RUN

    Original:

    1 2 3
    4 5 6

    New dimensions:
    r = 3
    c = 2

    Total elements:
    2 * 3 = 6
    3 * 2 = 6

    Reshape possible.

    Iteration 1:

    i = 0, j = 0
    value = 1

    index = 0 * 3 + 0 = 0

    newRow = 0 / 2 = 0
    newCol = 0 % 2 = 0

    result[0][0] = 1

    Iteration 2:

    i = 0, j = 1
    value = 2

    index = 0 * 3 + 1 = 1

    newRow = 1 / 2 = 0
    newCol = 1 % 2 = 1

    result[0][1] = 2

    Iteration 3:

    i = 0, j = 2
    value = 3

    index = 0 * 3 + 2 = 2

    newRow = 2 / 2 = 1
    newCol = 2 % 2 = 0

    result[1][0] = 3

    Iteration 4:

    i = 1, j = 0
    value = 4

    index = 1 * 3 + 0 = 3

    newRow = 3 / 2 = 1
    newCol = 3 % 2 = 1

    result[1][1] = 4

    Iteration 5:

    i = 1, j = 1
    value = 5

    index = 1 * 3 + 1 = 4

    newRow = 4 / 2 = 2
    newCol = 4 % 2 = 0

    result[2][0] = 5

    Iteration 6:

    i = 1, j = 2
    value = 6

    index = 1 * 3 + 2 = 5

    newRow = 5 / 2 = 2
    newCol = 5 % 2 = 1

    result[2][1] = 6

    Final Result:

    1 2
    3 4
    5 6

    5. COMPLETE SAMPLE INPUT

    Input:
    2 3
    1 2 3
    4 5 6
    3 2

    Output:
    1 2
    3 4
    5 6

    6. COMPLEXITY

    Let:
    rows = Original rows
    cols = Original columns
    r = New rows
    c = New columns

    Matrix Reshape:

    Time:
    O(rows * cols)

    Why?
    Every original element is processed once.

    Auxiliary Space:
    O(r * c)

    Why?
    A new result matrix of r x c is created.

    7. IMPORTANT OBSERVATIONS

    1. Total elements must remain unchanged.

    2. Original traversal is row-major.

    3. Reshaping does not change the relative
       order of elements.

    4. Original cols is used in the linear index.

    5. New cols is used in the new coordinate formula.

    6. Division gives the new row.

    7. Modulo gives the new column.

    8. Same dimensions are also a valid reshape.

    9. If reshape is impossible, return original matrix.

    10. No sorting, swapping or rotation happens.

    8. COMMON MISTAKES

    1. Using newCols instead of original cols in:
       index = i * cols + j

    2. Using original cols instead of newCols in:
       newRow = index / newCols

    3. Forgetting the element-count condition.

    4. Confusing division and modulo.

    5. Changing traversal order accidentally.

    6. Accessing matrix[0] without checking emptiness.

    7. Creating the result matrix with incorrect dimensions.

    Final Recall:

    Original (i, j)
          |
          v
    index = i * cols + j
          |
          v
    newRow = index / newCols
    newCol = index % newCols
          |
          v
    result[newRow][newCol] = matrix[i][j]

    Core Pattern:
    Flatten coordinates -> Remap coordinates.
*/
