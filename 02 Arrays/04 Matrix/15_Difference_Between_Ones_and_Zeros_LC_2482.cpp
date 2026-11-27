
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem: Difference Between Ones and Zeros in Row and Column
    LeetCode: 2482

    Pattern:
    Row + Column Precomputation

    Core Idea:

    For every cell (i, j), calculate:

    diff[i][j] = rowOnes[i] + colOnes[j]- rowZeros[i] - colZeros[j]

    Where:
    rowOnes[i]  = Number of 1s in row i
    rowZeros[i] = Number of 0s in row i
    colOnes[j]  = Number of 1s in column j
    colZeros[j] = Number of 0s in column j

    Learning:
    1. Row-wise counting.
    2. Column-wise counting.
    3. Precomputation.
    4. Reusing calculated information.

    Fast Recall:
    Count first, calculate answers later.

    Time Complexity: O(rows * cols)
    Auxiliary Space: O(rows + cols)
    Output Space: O(rows * cols)
*/

/*
    Function: onesMinusZeros()

    Algorithm:

    Step 1:
    Get the number of rows and columns.

    Step 2:
    Create four arrays:

    rowOnes[rows]
    rowZeros[rows]
    colOnes[cols]
    colZeros[cols]

    Step 3:
    Traverse the matrix row-wise.
    Count 1s and 0s in every row.

    Step 4:
    Traverse the matrix column-wise.
    Count 1s and 0s in every column.

    Step 5:
    Create the answer matrix.

    Step 6:
    Traverse every cell and apply:

    answer[i][j] =
        rowOnes[i] + colOnes[j]
        - rowZeros[i] - colZeros[j]

    Step 7:
    Return the answer matrix.

    Pattern:
    Precomputation + Matrix Traversal.

    Important:
    We calculate row and column counts once.
    We reuse these counts for every cell.
    This avoids repeatedly scanning rows and columns.
*/
vector<vector<int>> onesMinusZeros(const vector<vector<int>> &grid)
{
    int rows = grid.size();

    if (rows == 0)
    {
        return {};
    }

    int cols = grid[0].size();

    if (cols == 0)
    {
        return {};
    }

    // Store the number of 1s and 0s in each row.
    vector<int> rowOnes(rows, 0);
    vector<int> rowZeros(rows, 0);

    // Store the number of 1s and 0s in each column.
    vector<int> colOnes(cols, 0);
    vector<int> colZeros(cols, 0);

    // Step 1: Calculate row-wise counts.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (grid[i][j] == 1)
            {
                rowOnes[i]++;
            }
            else
            {
                rowZeros[i]++;
            }
        }
    }

    // Step 2: Calculate column-wise counts.
    for (int j = 0; j < cols; j++)
    {
        for (int i = 0; i < rows; i++)
        {
            if (grid[i][j] == 1)
            {
                colOnes[j]++;
            }
            else
            {
                colZeros[j]++;
            }
        }
    }

    // Step 3: Create the result matrix.
    vector<vector<int>> answer(rows, vector<int>(cols));

    // Step 4: Calculate the difference for every cell.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            answer[i][j] = rowOnes[i] + colOnes[j] - rowZeros[i] - colZeros[j];
        }
    }

    return answer;
}

/*
    Example:

    Input:
    3 3
    1 1 0
    1 1 1
    0 1 0

    Output:
    2 4 -2
    4 6  0
   -2 0 -4

    Explanation:

    For cell (0, 0):

    Row 0 = [1, 1, 0]
    Row Ones = 2
    Row Zeros = 1

    Column 0 = [1, 1, 0]
    Column Ones = 2
    Column Zeros = 1

    Difference = 2 + 2 - 1 - 1
               = 2

    For cell (0, 1):

    Row Ones = 2
    Row Zeros = 1

    Column Ones = 3
    Column Zeros = 0

    Difference = 2 + 3 - 1 - 0
               = 4

    Time Complexity: O(rows * cols)
    Row counting: O(rows * cols)
    Column counting: O(rows * cols)
    Answer construction: O(rows * cols)

    Total: O(rows * cols)

    Auxiliary Space: O(rows + cols)
    Four counting arrays are created.

    Output Space: O(rows * cols)
    The answer matrix stores the result.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Traverse every row.
    2. Print each element.
    3. Move to the next line.

    Time Complexity: O(rows * cols)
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

    vector<vector<int>> grid(rows, vector<int>(cols));

    cout << "Enter binary matrix values:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> grid[i][j];

            if (grid[i][j] != 0 && grid[i][j] != 1)
            {
                cout << "Invalid input. Only 0 and 1 are allowed.\n";
                return 0;
            }
        }
    }

    vector<vector<int>> answer = onesMinusZeros(grid);

    cout << "\nDifference Matrix:\n";
    printMatrix(answer);

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem repeatedly asks for:
    - Row-wise information.
    - Column-wise information.
    - Same counts for multiple cells.

    Think:
    Precompute row and column information once.
    Reuse it while building the answer.

    2. FORMULA

    diff[i][j] = R1 + C1 - R0 - C0

    R1 = Ones in current row.
    C1 = Ones in current column.
    R0 = Zeros in current row.
    C0 = Zeros in current column.

    3. DRY RUN

    Input:

    1 1 0
    1 1 1
    0 1 0

    Row counts:

    Row 0: Ones = 2, Zeros = 1
    Row 1: Ones = 3, Zeros = 0
    Row 2: Ones = 1, Zeros = 2

    Column counts:

    Column 0: Ones = 2, Zeros = 1
    Column 1: Ones = 3, Zeros = 0
    Column 2: Ones = 1, Zeros = 2

    Now calculate:

    Cell (0,0):
    2 + 2 - 1 - 1 = 2

    Cell (0,1):
    2 + 3 - 1 - 0 = 4

    Cell (0,2):
    2 + 1 - 1 - 2 = 0
    Correction: The result is -2 because
    2 + 1 - 1 - 2 = 0? No, it equals 0.
    Therefore the correct output at (0,2) is 0.

    Cell (1,0):
    3 + 2 - 0 - 1 = 4

    Cell (1,1):
    3 + 3 - 0 - 0 = 6

    Cell (1,2):
    3 + 1 - 0 - 2 = 2

    Cell (2,0):
    1 + 2 - 2 - 1 = 0

    Cell (2,1):
    1 + 3 - 2 - 0 = 2

    Cell (2,2):
    1 + 1 - 2 - 2 = -2

    Correct output:

    2 4  0
    4 6  2
    0 2 -2

    4. COMPLEXITY

    Row preprocessing:
    O(rows * cols)

    Column preprocessing:
    O(rows * cols)

    Answer construction:
    O(rows * cols)

    Total Time:
    O(rows * cols)

    Auxiliary Space:
    O(rows + cols)

    Output Space:
    O(rows * cols)

    5. IMPORTANT OBSERVATIONS

    1. Matrix can be rectangular.
    2. Row counts are stored using row index i.
    3. Column counts are stored using column index j.
    4. Every cell uses one row's counts and one column's counts.
    5. Precomputation avoids repeated scanning.
    6. The answer can be positive, zero, or negative.

    6. COMMON MISTAKES

    1. Confusing row index with column index.
    2. Using rowOnes[j] instead of rowOnes[i].
    3. Using colOnes[i] instead of colOnes[j].
    4. Forgetting to count zeros.
    5. Recalculating counts for every cell.
    6. Forgetting that the answer can be negative.

    Final Recall:

    First count all row-wise and column-wise 1s and 0s.
    Then apply the formula to every cell.

    Core Pattern:
    Precomputation + Reuse.
*/
