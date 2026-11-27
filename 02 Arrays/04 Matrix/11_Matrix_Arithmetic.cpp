
#include <iostream>
#include <vector>
using namespace std;

/*
    Topic   : Matrix Arithmetic
    File    : 11_Matrix_Arithmetic.cpp

    Concepts:
    1. Matrix Addition
    2. Matrix Subtraction
    3. Scalar Multiplication
    4. Matrix Multiplication

    Pattern:
    Element-wise Operations + Triple Nested Loops

    Fast Recall:

    Addition:
    C[i][j] = A[i][j] + B[i][j]

    Subtraction:
    C[i][j] = A[i][j] - B[i][j]

    Scalar Multiplication:
    C[i][j] = A[i][j] * scalar

    Matrix Multiplication:
    C[i][j] += A[i][k] * B[k][j]

    Matrix Multiplication Dimensions:

    A = r1 x c1
    B = r2 x c2

    Multiplication possible only when:
    c1 == r2

    Result:
    r1 x c2
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Traverse each row.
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
    Function: addMatrices()

    Algorithm:
    1. Get rows and columns of matrix A.
    2. Create a result matrix of the same dimensions.
    3. Traverse every position.
    4. Add corresponding elements of A and B.
    5. Store the sum in the result matrix.
    6. Return the result.

    Pattern:
    Element-wise Operation.

    Formula:
    result[i][j] = A[i][j] + B[i][j]

    Requirement:
    Both matrices must have the same dimensions.
*/
vector<vector<int>> addMatrices(
    const vector<vector<int>> &A,
    const vector<vector<int>> &B)
{
    int rows = A.size();
    int cols = A[0].size();

    vector<vector<int>> result(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i][j] = A[i][j] + B[i][j];
        }
    }

    return result;
}

/*
    Example:

    Matrix A:
    1 2
    3 4

    Matrix B:
    5 6
    7 8

    Output:
    6  8
    10 12

    Explanation:

    result[0][0] = 1 + 5 = 6
    result[0][1] = 2 + 6 = 8
    result[1][0] = 3 + 7 = 10
    result[1][1] = 4 + 8 = 12

    Time Complexity: O(rows * cols)
    Every position requires one addition.

    Auxiliary Space: O(rows * cols)
    A new result matrix is created.
*/

/*
    Function: subtractMatrices()

    Algorithm:
    1. Get rows and columns of matrix A.
    2. Create a result matrix of the same dimensions.
    3. Traverse every position.
    4. Subtract corresponding elements of B from A.
    5. Store the difference.
    6. Return the result.

    Pattern:
    Element-wise Operation.

    Formula:
    result[i][j] = A[i][j] - B[i][j]

    Requirement:
    Both matrices must have the same dimensions.
*/
vector<vector<int>> subtractMatrices(
    const vector<vector<int>> &A,
    const vector<vector<int>> &B)
{
    int rows = A.size();
    int cols = A[0].size();

    vector<vector<int>> result(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i][j] = A[i][j] - B[i][j];
        }
    }

    return result;
}

/*
    Example:

    Matrix A:
    8 7
    6 5

    Matrix B:
    1 2
    3 4

    Output:
    7 5
    3 1

    Explanation:

    result[0][0] = 8 - 1 = 7
    result[0][1] = 7 - 2 = 5
    result[1][0] = 6 - 3 = 3
    result[1][1] = 5 - 4 = 1

    Time Complexity: O(rows * cols)
    Every position requires one subtraction.

    Auxiliary Space: O(rows * cols)
    A new result matrix is created.
*/

/*
    Function: scalarMultiplication()

    Algorithm:
    1. Get matrix dimensions.
    2. Create a result matrix.
    3. Traverse every element.
    4. Multiply the element by the scalar.
    5. Store the result.
    6. Return the result.

    Pattern:
    Element-wise Transformation.

    Formula:
    result[i][j] = matrix[i][j] * scalar

    Important:
    Scalar is a single number, not another matrix.
*/
vector<vector<int>> scalarMultiplication(
    const vector<vector<int>> &matrix,
    int scalar)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    vector<vector<int>> result(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i][j] = matrix[i][j] * scalar;
        }
    }

    return result;
}

/*
    Example:

    Matrix:
    1 2
    3 4

    Scalar:
    3

    Output:
    3  6
    9  12

    Explanation:

    result[0][0] = 1 * 3 = 3
    result[0][1] = 2 * 3 = 6
    result[1][0] = 3 * 3 = 9
    result[1][1] = 4 * 3 = 12

    Time Complexity: O(rows * cols)
    Every element is multiplied once.

    Auxiliary Space: O(rows * cols)
    A new result matrix is created.
*/

/*
    Function: multiplyMatrices()

    Algorithm:
    1. Get dimensions of A and B.
    2. Check multiplication compatibility:
       A columns must equal B rows.
    3. Create result matrix of dimensions r1 x c2.
    4. Initialize all result elements to zero.
    5. Use three nested loops:

       i = Select row from A.
       j = Select column from B.
       k = Calculate dot product.

    6. Accumulate:
       result[i][j] += A[i][k] * B[k][j]

    7. Return result.

    Pattern:
    Triple Nested Loops + Dot Product.

    Fast Recall:
    Row of A x Column of B.

    Formula:
    C[i][j] = Sum(A[i][k] * B[k][j])

    Dimensions:

    A = r1 x c1
    B = r2 x c2

    Condition:
    c1 == r2

    Result:
    r1 x c2
*/
vector<vector<long long>> multiplyMatrices(
    const vector<vector<int>> &A,
    const vector<vector<int>> &B)
{
    int r1 = A.size();
    int c1 = A[0].size();
    int c2 = B[0].size();

    vector<vector<long long>> result(
        r1, vector<long long>(c2, 0));

    for (int i = 0; i < r1; i++)
    {
        for (int j = 0; j < c2; j++)
        {
            for (int k = 0; k < c1; k++)
            {
                result[i][j] +=
                    1LL * A[i][k] * B[k][j];
            }
        }
    }

    return result;
}

/*
    Example:

    Matrix A:
    1 2 3
    4 5 6

    Matrix B:
    7  8
    9  10
    11 12

    Dimensions:
    A = 2 x 3
    B = 3 x 2

    Result = 2 x 2

    Output:
    58  64
    139 154

    Explanation:

    result[0][0]:
    (1 * 7) + (2 * 9) + (3 * 11)
    = 7 + 18 + 33
    = 58

    result[0][1]:
    (1 * 8) + (2 * 10) + (3 * 12)
    = 8 + 20 + 36
    = 64

    result[1][0]:
    (4 * 7) + (5 * 9) + (6 * 11)
    = 28 + 45 + 66
    = 139

    result[1][1]:
    (4 * 8) + (5 * 10) + (6 * 12)
    = 32 + 50 + 72
    = 154

    Time Complexity: O(r1 * c1 * c2)
    Three nested loops:
    i runs r1 times.
    j runs c2 times.
    k runs c1 times.

    Auxiliary Space: O(r1 * c2)
    Result matrix requires r1 * c2 elements.
*/

/*
    Function: readMatrix()

    Algorithm:
    1. Receive matrix dimensions.
    2. Create a matrix of those dimensions.
    3. Read all elements.
    4. Return the populated matrix.

    Pattern:
    Matrix Input + Nested Loop Traversal.
*/
vector<vector<int>> readMatrix(int rows, int cols)
{
    vector<vector<int>> matrix(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    return matrix;
}

/*
    Example:

    Dimensions:
    2 2

    Input:
    1 2
    3 4

    Output:
    Matrix containing:
    1 2
    3 4

    Time Complexity: O(rows * cols)
    Every element is read once.

    Auxiliary Space: O(rows * cols)
    A matrix is created to store the input.
*/

/*
    Function: printLongLongMatrix()

    Algorithm:
    Traverse every row and print each long long value.

    Purpose:
    Matrix multiplication uses long long result values
    to reduce the risk of integer overflow.
*/
void printLongLongMatrix(const vector<vector<long long>> &matrix)
{
    for (const auto &row : matrix)
    {
        for (long long value : row)
        {
            cout << value << " ";
        }

        cout << '\n';
    }
}

/*
    Example:

    Input:
    58 64
    139 154

    Output:
    58 64
    139 154

    Time Complexity: O(rows * cols)
    Every element is printed once.

    Auxiliary Space: O(1)
    No additional data structure is used.
*/

int main()
{
    int rowsA, colsA;
    int rowsB, colsB;

    cout << "Enter dimensions of Matrix A: ";
    cin >> rowsA >> colsA;

    if (rowsA <= 0 || colsA <= 0)
    {
        cout << "Invalid dimensions for Matrix A.\n";
        return 0;
    }

    cout << "Enter Matrix A elements:\n";
    vector<vector<int>> A = readMatrix(rowsA, colsA);

    cout << "Enter dimensions of Matrix B: ";
    cin >> rowsB >> colsB;

    if (rowsB <= 0 || colsB <= 0)
    {
        cout << "Invalid dimensions for Matrix B.\n";
        return 0;
    }

    cout << "Enter Matrix B elements:\n";
    vector<vector<int>> B = readMatrix(rowsB, colsB);

    /*
        Addition and subtraction require identical
        dimensions.
    */
    if (rowsA == rowsB && colsA == colsB)
    {
        cout << "\nMatrix Addition:\n";
        printMatrix(addMatrices(A, B));

        cout << "\nMatrix Subtraction:\n";
        printMatrix(subtractMatrices(A, B));
    }
    else
    {
        cout << "\nAddition and subtraction not possible."
             << " Dimensions must match.\n";
    }

    int scalar;

    cout << "\nEnter scalar: ";
    cin >> scalar;

    cout << "\nScalar Multiplication of Matrix A:\n";
    printMatrix(scalarMultiplication(A, scalar));

    /*
        Matrix multiplication is possible only when
        columns of A equal rows of B.
    */
    if (colsA == rowsB)
    {
        cout << "\nMatrix Multiplication:\n";
        printLongLongMatrix(multiplyMatrices(A, B));
    }
    else
    {
        cout << "\nMatrix multiplication not possible."
             << " Columns of A must equal rows of B.\n";
    }

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If the problem asks:
    - Add or subtract two matrices.
    - Multiply every element by a constant.
    - Multiply two matrices.

    Identify whether the operation is element-wise
    or based on row-column dot products.

    2. ELEMENT-WISE OPERATIONS

    Addition:
    C[i][j] = A[i][j] + B[i][j]

    Subtraction:
    C[i][j] = A[i][j] - B[i][j]

    Scalar:
    C[i][j] = A[i][j] * scalar

    All three use two nested loops.

    Addition and subtraction require:
    rowsA == rowsB
    colsA == colsB

    Scalar multiplication needs only one matrix.

    3. MATRIX MULTIPLICATION

    A = r1 x c1
    B = r2 x c2

    Multiplication condition:
    c1 == r2

    Result dimensions:
    r1 x c2

    Three loops:

    i = Select row of A.
    j = Select column of B.
    k = Traverse common dimension.

    Formula:

    C[i][j] =
    A[i][0] * B[0][j]
    + A[i][1] * B[1][j]
    + ...
    + A[i][c1-1] * B[c1-1][j]

    4. DRY RUN: MATRIX MULTIPLICATION

    A:
    1 2 3
    4 5 6

    B:
    7  8
    9  10
    11 12

    Calculate C[0][0]:

    i = 0
    j = 0

    k = 0:
    1 * 7 = 7

    k = 1:
    2 * 9 = 18

    k = 2:
    3 * 11 = 33

    C[0][0] = 7 + 18 + 33 = 58

    Calculate C[0][1]:

    i = 0
    j = 1

    k = 0:
    1 * 8 = 8

    k = 1:
    2 * 10 = 20

    k = 2:
    3 * 12 = 36

    C[0][1] = 8 + 20 + 36 = 64

    Calculate C[1][0]:

    C[1][0] = 4*7 + 5*9 + 6*11
             = 28 + 45 + 66
             = 139

    Calculate C[1][1]:

    C[1][1] = 4*8 + 5*10 + 6*12
             = 32 + 50 + 72
             = 154

    Final Result:

    58 64
    139 154

    5. COMPLEXITY SUMMARY

    Function                    Time                  Space

    printMatrix                 O(r*c)                O(1)
    addMatrices                 O(r*c)                O(r*c)
    subtractMatrices            O(r*c)                O(r*c)
    scalarMultiplication        O(r*c)                O(r*c)
    multiplyMatrices            O(r1*c1*c2)           O(r1*c2)
    readMatrix                  O(r*c)                O(r*c)
    printLongLongMatrix         O(r*c)                O(1)

    Note:
    For arithmetic functions, result matrix storage
    is counted as auxiliary/output space.

    6. IMPORTANT OBSERVATIONS

    1. Addition and subtraction require equal dimensions.

    2. Matrix multiplication does not require both
       matrices to be square.

    3. Multiplication requires:
       Columns of A = Rows of B.

    4. Result dimensions are:
       Rows of A x Columns of B.

    5. Matrix multiplication is not commutative:
       A * B is generally not equal to B * A.

    6. Matrix multiplication is associative:
       (A * B) * C = A * (B * C), when dimensions
       are compatible.

    7. Matrix multiplication is distributive:
       A * (B + C) = A * B + A * C,
       when dimensions are compatible.

    8. The k loop accumulates the dot product.
       Result elements must start at zero.

    9. long long is used for multiplication results
       because intermediate sums can exceed int range.
       However, long long also has finite limits.

    7. COMMON MISTAKES

    1. Forgetting dimension checks.
    2. Using colsA as the result column count.
    3. Using incorrect B indexing.
    4. Forgetting to initialize result elements to zero.
    5. Confusing j and k loops.
    6. Assuming matrix multiplication is element-wise.
    7. Using int for potentially large accumulated sums.

    Final Recall:

    Addition       = Two loops.
    Subtraction    = Two loops.
    Scalar         = Two loops.
    Multiplication = Three loops.

    Matrix multiplication:
    Row of A x Column of B = One result element.
*/
