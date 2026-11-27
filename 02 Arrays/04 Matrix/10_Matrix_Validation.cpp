
#include <iostream>
#include <vector>
using namespace std;

/*
    Topic   : Matrix Validation
    File    : 10_Matrix_Validation.cpp

    Concepts:
    1. Matrix Equality
    2. Identity Matrix
    3. Symmetric Matrix
    4. Upper Triangular Matrix
    5. Lower Triangular Matrix
    6. Toeplitz Matrix

    Pattern:
    Matrix Validation + Coordinate Relationships

    Core Idea:
    Matrix ke elements ko given mathematical property
    ke according check karna.

    Fast Recall:

    Equality:
    Corresponding elements must be equal.

    Identity:
    Diagonal = 1, Remaining = 0.

    Symmetric:
    matrix[i][j] == matrix[j][i].

    Upper Triangular:
    i > j elements must be 0.

    Lower Triangular:
    i < j elements must be 0.

    Toeplitz:
    matrix[i][j] == matrix[i-1][j-1].

    Important:
    Identity, Symmetric, Upper Triangular and
    Lower Triangular require square matrices.

    Toeplitz and Equality can work with rectangular
    matrices.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Traverse every row.
    2. Print all elements of the current row.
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
    1 2 3
    4 5 6

    Output:
    1 2 3
    4 5 6

    Time Complexity: O(rows * cols)
    Every element is printed once.

    Auxiliary Space: O(1)
    No additional data structure is used.
*/

/*
    Function: areMatricesEqual()

    Algorithm:
    1. Compare number of rows of both matrices.
    2. Compare number of columns of both matrices.
    3. If dimensions differ, return false.
    4. Compare corresponding elements.
    5. If any element differs, return false.
    6. If all elements match, return true.

    Pattern:
    Element-wise Comparison.

    Fast Recall:
    Same dimensions + Same corresponding elements.

    Important:
    Dimension validation must happen before
    accessing corresponding elements.
*/
bool areMatricesEqual(const vector<vector<int>> &matrix1, const vector<vector<int>> &matrix2)
{
    int rows = matrix1.size();
    int cols = matrix1.empty() ? 0 : matrix1[0].size();

    int rows2 = matrix2.size();
    int cols2 = matrix2.empty() ? 0 : matrix2[0].size();

    if (rows != rows2 || cols != cols2)
    {
        return false;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix1[i][j] != matrix2[i][j])
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example:

    Matrix 1:
    1 2
    3 4

    Matrix 2:
    1 2
    3 4

    Output:
    true

    Explanation:
    Dimensions are equal and every corresponding
    element is equal.

    Different dimensions:
    Matrix 1: 1 2
              3 4

    Matrix 2: 1 2 3
              4 5 6

    Output:
    false

    Time Complexity: O(rows * cols)
    In the worst case, every element is compared.

    Auxiliary Space: O(1)
    Only dimension and loop variables are used.
*/

/*
    Function: isIdentityMatrix()

    Algorithm:
    1. Check whether the matrix is square.
    2. Traverse every element.
    3. If i == j, element must be 1.
    4. Otherwise, element must be 0.
    5. Return false immediately if any condition fails.
    6. Return true if all conditions pass.

    Pattern:
    Diagonal-based Validation.

    Fast Recall:
    Main diagonal = 1.
    All other positions = 0.

    Example:
    1 0 0
    0 1 0
    0 0 1

    Important:
    An identity matrix must be square.
*/
bool isIdentityMatrix(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();

    if (rows == 0)
    {
        return false;
    }

    int cols = matrix[0].size();

    if (rows != cols)
    {
        return false;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (i == j && matrix[i][j] != 1)
            {
                return false;
            }

            if (i != j && matrix[i][j] != 0)
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example:

    Input:
    1 0 0
    0 1 0
    0 0 1

    Output:
    true

    Explanation:
    All diagonal elements are 1.
    All non-diagonal elements are 0.

    Time Complexity: O(n²)
    Every element is checked.

    Auxiliary Space: O(1)
    Only loop variables are used.
*/

/*
    Function: isSymmetricMatrix()

    Algorithm:
    1. Check whether the matrix is square.
    2. Traverse only the upper triangle.
    3. Compare matrix[i][j] with matrix[j][i].
    4. If any pair differs, return false.
    5. Otherwise, return true.

    Pattern:
    Main Diagonal Reflection.

    Coordinate Relationship:
    matrix[i][j] == matrix[j][i]

    Fast Recall:
    Symmetric = Transpose of matrix equals original matrix.

    Important:
    We start j from i + 1 because:
    - Diagonal elements compare with themselves.
    - Each pair needs to be checked only once.
*/
bool isSymmetricMatrix(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    if (n == 0)
    {
        return false;
    }

    for (const auto &row : matrix)
    {
        if (row.size() != n)
        {
            return false;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (matrix[i][j] != matrix[j][i])
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example:

    Input:
    1 2 3
    2 4 5
    3 5 6

    Output:
    true

    Explanation:

    matrix[0][1] = matrix[1][0] = 2
    matrix[0][2] = matrix[2][0] = 3
    matrix[1][2] = matrix[2][1] = 5

    Every mirrored pair across the main diagonal
    contains equal values.

    Time Complexity: O(n²)
    Only upper-triangle elements are checked.

    Auxiliary Space: O(1)
    No additional matrix is created.
*/

/*
    Function: isUpperTriangular()

    Algorithm:
    1. Check whether the matrix is square.
    2. Traverse elements below the main diagonal.
    3. These positions satisfy i > j.
    4. Every such element must be 0.
    5. If any element is non-zero, return false.
    6. Otherwise, return true.

    Pattern:
    Triangular Region Validation.

    Fast Recall:
    Upper Triangular = Below diagonal is zero.

    Coordinate Condition:
    i > j

    Important:
    Main diagonal and elements above it can contain
    any integer values.
*/
bool isUpperTriangular(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    if (n == 0)
    {
        return false;
    }

    for (const auto &row : matrix)
    {
        if (row.size() != n)
        {
            return false;
        }
    }

    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (matrix[i][j] != 0)
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example:

    Input:
    1 2 3
    0 4 5
    0 0 6

    Output:
    true

    Explanation:

    Positions below the main diagonal:
    matrix[1][0] = 0
    matrix[2][0] = 0
    matrix[2][1] = 0

    All required elements are zero.

    Time Complexity: O(n²)
    Only elements below the main diagonal are checked.

    Auxiliary Space: O(1)
    Only loop variables are used.
*/

/*
    Function: isLowerTriangular()

    Algorithm:
    1. Check whether the matrix is square.
    2. Traverse elements above the main diagonal.
    3. These positions satisfy i < j.
    4. Every such element must be 0.
    5. If any element is non-zero, return false.
    6. Otherwise, return true.

    Pattern:
    Triangular Region Validation.

    Fast Recall:
    Lower Triangular = Above diagonal is zero.

    Coordinate Condition:
    i < j

    Important:
    Main diagonal and elements below it can contain
    any integer values.
*/
bool isLowerTriangular(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    if (n == 0)
    {
        return false;
    }

    for (const auto &row : matrix)
    {
        if (row.size() != n)
        {
            return false;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (matrix[i][j] != 0)
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example:

    Input:
    1 0 0
    2 4 0
    3 5 6

    Output:
    true

    Explanation:

    Positions above the main diagonal:
    matrix[0][1] = 0
    matrix[0][2] = 0
    matrix[1][2] = 0

    All required elements are zero.

    Time Complexity: O(n²)
    Only elements above the main diagonal are checked.

    Auxiliary Space: O(1)
    No additional data structure is used.
*/

/*
    Function: isToeplitzMatrix()

    Algorithm:
    1. Get the number of rows and columns.
    2. Start traversal from row 1 and column 1.
    3. Compare every element with its top-left neighbor.
    4. If matrix[i][j] differs from matrix[i-1][j-1],
       return false.
    5. If all comparisons match, return true.

    Pattern:
    Diagonal Relationship Validation.

    Coordinate Relationship:
    matrix[i][j] == matrix[i - 1][j - 1]

    Fast Recall:
    Every top-left to bottom-right diagonal
    must contain the same value.

    Important:
    Toeplitz matrices can be rectangular.
    First row and first column are starting boundaries
    of diagonals, so they have no top-left neighbor.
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

    for (int i = 1; i < rows; i++)
    {
        for (int j = 1; j < cols; j++)
        {
            if (matrix[i][j] != matrix[i - 1][j - 1])
            {
                return false;
            }
        }
    }

    return true;
}

/*
    Example:

    Input:
    1 2 3 4
    5 1 2 3
    6 5 1 2

    Output:
    true

    Explanation:

    Main diagonal:
    1 1 1

    Next diagonal:
    2 2 2

    Next diagonal:
    3 3

    Next diagonal:
    4

    Every top-left to bottom-right diagonal
    contains identical values.

    Time Complexity: O(rows * cols)
    Every element except the first row and first column
    is compared with its top-left neighbor.

    Auxiliary Space: O(1)
    Only loop variables are used.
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

    cout << "\nMatrix:\n";
    printMatrix(matrix);

    cout << "\nMatrix Equal To Itself: "
         << (areMatricesEqual(matrix, matrix) ? "Yes" : "No");

    cout << "\nIdentity Matrix: "
         << (isIdentityMatrix(matrix) ? "Yes" : "No");

    cout << "\nSymmetric Matrix: "
         << (isSymmetricMatrix(matrix) ? "Yes" : "No");

    cout << "\nUpper Triangular: "
         << (isUpperTriangular(matrix) ? "Yes" : "No");

    cout << "\nLower Triangular: "
         << (isLowerTriangular(matrix) ? "Yes" : "No");

    cout << "\nToeplitz Matrix: "
         << (isToeplitzMatrix(matrix) ? "Yes" : "No");

    cout << '\n';

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If the problem asks:
    - Check whether two matrices are identical.
    - Verify identity or symmetric property.
    - Check triangular matrix properties.
    - Verify diagonal relationships.

    Think:
    Matrix Validation + Coordinate Relationships.

    2. FAST RECALL FORMULAS

    Matrix Equality:
    Same dimensions and corresponding elements equal.

    Identity:
    i == j -> matrix[i][j] == 1
    i != j -> matrix[i][j] == 0

    Symmetric:
    matrix[i][j] == matrix[j][i]

    Upper Triangular:
    i > j -> matrix[i][j] == 0

    Lower Triangular:
    i < j -> matrix[i][j] == 0

    Toeplitz:
    matrix[i][j] == matrix[i-1][j-1]

    3. DRY RUN: SYMMETRIC MATRIX

    Matrix:
    1 2 3
    2 4 5
    3 5 6

    Start:
    i = 0, j = 1

    Compare:
    matrix[0][1] = 2
    matrix[1][0] = 2

    Equal.

    Next:
    i = 0, j = 2

    Compare:
    matrix[0][2] = 3
    matrix[2][0] = 3

    Equal.

    Next:
    i = 1, j = 2

    Compare:
    matrix[1][2] = 5
    matrix[2][1] = 5

    Equal.

    All pairs match.
    Result = true.

    4. DRY RUN: TOEPLITZ MATRIX

    Matrix:
    1 2 3 4
    5 1 2 3
    6 5 1 2

    Start:
    i = 1, j = 1

    Compare:
    matrix[1][1] = 1
    matrix[0][0] = 1

    Equal.

    Next:
    i = 1, j = 2

    Compare:
    matrix[1][2] = 2
    matrix[0][1] = 2

    Equal.

    Next:
    i = 1, j = 3

    Compare:
    matrix[1][3] = 3
    matrix[0][2] = 3

    Equal.

    Continue for remaining positions.
    Every comparison matches.
    Result = true.

    5. COMPLEXITY SUMMARY

    Function                  Time             Space

    printMatrix               O(rows * cols)   O(1)
    areMatricesEqual          O(rows * cols)   O(1)
    isIdentityMatrix          O(n²)            O(1)
    isSymmetricMatrix         O(n²)            O(1)
    isUpperTriangular         O(n²)            O(1)
    isLowerTriangular         O(n²)            O(1)
    isToeplitzMatrix          O(rows * cols)   O(1)

    Note:
    Validation functions can terminate early when
    a condition fails. Complexity represents
    worst-case execution.

    6. IMPORTANT OBSERVATIONS

    1. Equality requires dimension checking first.

    2. Identity matrix must be square.

    3. Symmetric matrix must be square.

    4. Upper and lower triangular matrices must be square.

    5. Toeplitz matrix can be rectangular.

    6. Symmetric means equality across the main diagonal,
       not equality across the secondary diagonal.

    7. Identity matrix is also symmetric, upper triangular
       and lower triangular.

    8. A diagonal matrix is both upper and lower triangular.

    9. A matrix can be both upper and lower triangular
       only when all off-diagonal elements are zero.

    10. Empty matrices are rejected by the property
        validation functions in this implementation.

    7. COMMON MISTAKES

    1. Forgetting dimension comparison in matrix equality.
    2. Checking symmetry on a rectangular matrix.
    3. Checking the wrong triangular region.
    4. Including the main diagonal in triangular checks.
    5. Starting Toeplitz traversal at row 0 or column 0.
    6. Confusing Toeplitz diagonals with anti-diagonals.
    7. Forgetting early return when a condition fails.

    Final Recall:

    Equality     = Compare corresponding cells.
    Identity     = Diagonal 1, rest 0.
    Symmetric    = Mirror across main diagonal.
    Upper        = Below diagonal zero.
    Lower        = Above diagonal zero.
    Toeplitz     = Same top-left to bottom-right diagonals.
*/
