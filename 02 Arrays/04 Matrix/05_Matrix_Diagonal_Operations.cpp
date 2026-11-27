
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

/*
TOPIC: MATRIX DIAGONAL OPERATIONS

PATTERN USED:
- Diagonal Observation
- Direct Index Access
- Coordinate Relationship

CORE APPROACH:
A square matrix has two important diagonals.

1. Main Diagonal:
   Row index = Column index.
   Condition: i == j
   Access: matrix[i][i]

2. Secondary Diagonal:
   Row index + Column index = n - 1.
   Condition: i + j == n - 1
   Access: matrix[i][n - 1 - i]

IMPORTANT:
Unlike normal matrix traversal, diagonal operations
visit only n elements instead of n * n elements.

*/

// Print all elements of the main diagonal.

/*
ALGORITHM:
1. Get the matrix size n.
2. Run a loop from i = 0 to n - 1.
3. Access matrix[i][i].
4. Print each diagonal element.

PATTERN:
Main Diagonal Observation.

FAST RECALL:
Main Diagonal -> Same row and column index.
matrix[i][i]
*/

void printMainDiagonal(const vector<vector<int>> &matrix)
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

Input Matrix:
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
WHY: Visits exactly n diagonal elements.

SPACE COMPLEXITY: O(1)
WHY: Only loop variable and matrix size are used.
*/

// Print all elements of the secondary diagonal.

/*
ALGORITHM:
1. Get the matrix size n.
2. Run a loop from i = 0 to n - 1.
3. Calculate column index = n - 1 - i.
4. Access matrix[i][n - 1 - i].
5. Print each diagonal element.

PATTERN:
Secondary Diagonal Observation.

FAST RECALL:
Secondary Diagonal -> Row + Column = n - 1.
matrix[i][n - 1 - i]
*/

void printSecondaryDiagonal(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    cout << "\nSecondary Diagonal:\n";

    for (int i = 0; i < n; i++)
    {
        cout << matrix[i][n - 1 - i] << " ";
    }

    cout << '\n';
}

/*
EXAMPLE:

Input Matrix:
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
WHY: Visits exactly n diagonal elements.

SPACE COMPLEXITY: O(1)
WHY: Only loop variable and matrix size are used.
*/

// Calculate the sum of the main diagonal.

/*
ALGORITHM:
1. Initialize sum = 0.
2. Traverse i from 0 to n - 1.
3. Add matrix[i][i] to sum.
4. Return the final sum.

PATTERN:
Diagonal Traversal + Accumulation.

FAST RECALL:
Main Diagonal Sum:
sum += matrix[i][i]
*/

long long mainDiagonalSum(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    long long sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += matrix[i][i];
    }

    return sum;
}

/*
EXAMPLE:

Input Matrix:
    1  2  3
    4  5  6
    7  8  9

Calculation:
sum = 1 + 5 + 9
    = 15

Output:
15

TIME COMPLEXITY: O(n)
WHY: One loop visits n main diagonal elements.

SPACE COMPLEXITY: O(1)
WHY: Only one sum variable is maintained.
*/

// Calculate the sum of the secondary diagonal.

/*
ALGORITHM:
1. Initialize sum = 0.
2. Traverse i from 0 to n - 1.
3. Access matrix[i][n - 1 - i].
4. Add the element to sum.
5. Return the final sum.

PATTERN:
Diagonal Traversal + Accumulation.

FAST RECALL:
Secondary Diagonal Sum:
sum += matrix[i][n - 1 - i]
*/

long long secondaryDiagonalSum(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    long long sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += matrix[i][n - 1 - i];
    }

    return sum;
}

/*
EXAMPLE:

Input Matrix:
    1  2  3
    4  5  6
    7  8  9

Calculation:
sum = 3 + 5 + 7
    = 15

Output:
15

TIME COMPLEXITY: O(n)
WHY: One loop visits n secondary diagonal elements.

SPACE COMPLEXITY: O(1)
WHY: Only one sum variable is maintained.
*/

// Calculate the trace of a square matrix.

/*
ALGORITHM:
1. Find the sum of the main diagonal.
2. Return that sum as the matrix trace.

PATTERN:
Mathematical Property + Reusing Existing Function.

FAST RECALL:
Matrix Trace = Main Diagonal Sum.

IMPORTANT:
Trace is defined for square matrices.
No need to write another diagonal traversal.
Reuse mainDiagonalSum().
*/

long long matrixTrace(const vector<vector<int>> &matrix)
{
    return mainDiagonalSum(matrix);
}

/*
EXAMPLE:

Input Matrix:
    1  2  3
    4  5  6
    7  8  9

Main Diagonal:
1, 5, 9

Trace = 1 + 5 + 9
      = 15

Output:
15

TIME COMPLEXITY: O(n)
WHY: Calls mainDiagonalSum(), which traverses n elements.

SPACE COMPLEXITY: O(1)
WHY: No additional data structure is created.
*/

// Calculate the absolute difference between diagonal sums.

/*
ALGORITHM:
1. Calculate main diagonal sum.
2. Calculate secondary diagonal sum.
3. Subtract both sums.
4. Take the absolute value of the difference.
5. Return the result.

PATTERN:
Two Independent Aggregations + Absolute Difference.

FAST RECALL:
Difference = |Main Sum - Secondary Sum|.

IMPORTANT:
The center element of an odd-sized matrix belongs
to both diagonals. It is included in both sums.
*/

long long diagonalDifference(const vector<vector<int>> &matrix)
{
    long long mainSum = mainDiagonalSum(matrix);
    long long secondarySum = secondaryDiagonalSum(matrix);

    long long difference = mainSum - secondarySum;

    return difference < 0 ? -difference : difference;
}

/*
EXAMPLE:

Input Matrix:
    1  2  3
    4  5  6
    7  8  9

Main Diagonal Sum = 15
Secondary Sum = 15

Difference = |15 - 15|
           = 0

Output:
0

TIME COMPLEXITY: O(n)
WHY:
Two diagonal traversals take O(n) + O(n).
Therefore, overall complexity is O(n).

SPACE COMPLEXITY: O(1)
WHY: Only a fixed number of variables are used.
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

    cout << "Enter matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> matrix[i][j];
        }
    }

    printMainDiagonal(matrix);

    printSecondaryDiagonal(matrix);

    cout << "\nMain Diagonal Sum      : "
         << mainDiagonalSum(matrix);

    cout << "\nSecondary Diagonal Sum : "
         << secondaryDiagonalSum(matrix);

    cout << "\nMatrix Trace           : "
         << matrixTrace(matrix);

    cout << "\nDiagonal Difference    : "
         << diagonalDifference(matrix);

    cout << '\n';

    return 0;
}

/*
REVISION NOTES

PATTERN RECOGNITION:

1. Main Diagonal:
   matrix[i][i]

2. Secondary Diagonal:
   matrix[i][n - 1 - i]

3. Main Diagonal Sum:
   sum += matrix[i][i]

4. Secondary Diagonal Sum:
   sum += matrix[i][n - 1 - i]

5. Matrix Trace:
   Trace = Main Diagonal Sum.

6. Diagonal Difference:
   abs(Main Sum - Secondary Sum).

DRY RUN:

Example Matrix (3 x 3):

    1  2  3
    4  5  6
    7  8  9

MAIN DIAGONAL:

i = 0 -> matrix[0][0] = 1
i = 1 -> matrix[1][1] = 5
i = 2 -> matrix[2][2] = 9

Main Diagonal = 1, 5, 9
Main Sum = 15

SECONDARY DIAGONAL:

n = 3

i = 0 -> column = 3 - 1 - 0 = 2
         matrix[0][2] = 3

i = 1 -> column = 3 - 1 - 1 = 1
         matrix[1][1] = 5

i = 2 -> column = 3 - 1 - 2 = 0
         matrix[2][0] = 7

Secondary Diagonal = 3, 5, 7
Secondary Sum = 15

MATRIX TRACE:

Trace = Main Diagonal Sum
      = 15

DIAGONAL DIFFERENCE:

= |Main Sum - Secondary Sum|
= |15 - 15|
= 0

SAMPLE INPUT:

3
1 2 3
4 5 6
7 8 9

SAMPLE OUTPUT:

Main Diagonal:
1 5 9

Secondary Diagonal:
3 5 7

Main Diagonal Sum      : 15
Secondary Diagonal Sum : 15
Matrix Trace           : 15
Diagonal Difference    : 0

TIME COMPLEXITY:

printMainDiagonal()       : O(n)
printSecondaryDiagonal()  : O(n)
mainDiagonalSum()         : O(n)
secondaryDiagonalSum()    : O(n)
matrixTrace()             : O(n)
diagonalDifference()      : O(n)

WHY:
Each diagonal contains exactly n elements.
Every operation uses one or two linear diagonal traversals.
O(n) + O(n) = O(n).

SPACE COMPLEXITY:

O(1) Auxiliary Space per function.

WHY:
Only a fixed number of variables are used.
No additional matrix or data structure is created.

IMPORTANT OBSERVATIONS:

1. These operations require a square matrix.

2. Main diagonal condition:
   row == column.

3. Secondary diagonal condition:
   row + column == n - 1.

4. For odd-sized matrices, both diagonals share
   the center element.

5. For even-sized matrices, the diagonals do not
   share any element.

6. Matrix trace is always the main diagonal sum.

7. Diagonal operations take O(n), whereas complete
   matrix traversal takes O(n * n).

8. Use long long for diagonal sums and their difference.

9. The current implementation retains the complete
   matrix in memory, but diagonal operations themselves
   require only O(1) auxiliary space.
*/
