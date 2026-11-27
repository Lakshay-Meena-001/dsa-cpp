
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

/*
TOPIC: MATRIX COLUMN OPERATIONS

PATTERN USED:
- Column-wise Traversal
- Running Aggregation
- Running Maximum / Minimum
- Best Candidate Selection

CORE APPROACH:
Process one complete column at a time.
The outer loop selects the current column.
The inner loop processes every row of that column.

IMPORTANT:
For column operations, keep the column fixed and
move across rows.

*/

// Print every column separately.

/*
ALGORITHM:
1. Traverse columns using j.
2. Print the current column index.
3. Traverse all rows using i.
4. Print matrix[i][j].
5. Move to the next column.

PATTERN:
Column-wise Traversal.

FAST RECALL:
Fix column (j), move through rows (i).
*/

void printColumns(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nColumns:\n";

    for (int j = 0; j < cols; j++)
    {
        cout << "Column " << j << " : ";

        for (int i = 0; i < rows; i++)
        {
            cout << matrix[i][j] << " ";
        }

        cout << '\n';
    }
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column 0 : 4 8 5
Column 1 : 2 1 9
Column 2 : 6 3 2

WHY:
First column contains 4, 8, 5.
Second column contains 2, 1, 9.
Third column contains 6, 3, 2.

TIME COMPLEXITY: O(rows * cols)
WHY: Every matrix element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only loop variables are used.
*/

// Calculate the sum of every column.

/*
ALGORITHM:
1. Select the current column using j.
2. Initialize sum = 0.
3. Traverse every row using i.
4. Add matrix[i][j] to sum.
5. Print the column sum.
6. Reset sum for the next column.

PATTERN:
Column-wise Accumulation.

FAST RECALL:
Initialize sum inside the outer loop.
sum += matrix[i][j];
*/

void columnSum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nColumn Sum:\n";

    for (int j = 0; j < cols; j++)
    {
        long long sum = 0;

        for (int i = 0; i < rows; i++)
        {
            sum += matrix[i][j];
        }

        cout << "Column " << j << " = " << sum << '\n';
    }
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column 0 = 17
Column 1 = 12
Column 2 = 11

WHY:
Column 0: 4 + 8 + 5 = 17
Column 1: 2 + 1 + 9 = 12
Column 2: 6 + 3 + 2 = 11

TIME COMPLEXITY: O(rows * cols)
WHY: Every element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only one sum variable and loop variables are used.
*/

// Calculate the average of every column.

/*
ALGORITHM:
1. Select the current column.
2. Initialize sum = 0.
3. Add all elements of that column.
4. Divide sum by the number of rows.
5. Print the average.
6. Repeat for remaining columns.

PATTERN:
Column-wise Accumulation + Average Calculation.

FAST RECALL:
Column Average = Column Sum / rows.

IMPORTANT:
Use floating-point division to preserve decimal values.
*/

void columnAverage(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nColumn Average:\n";

    for (int j = 0; j < cols; j++)
    {
        long long sum = 0;

        for (int i = 0; i < rows; i++)
        {
            sum += matrix[i][j];
        }

        double average = static_cast<double>(sum) / rows;

        cout << "Column " << j << " = " << average << '\n';
    }
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column 0 = 5.66667
Column 1 = 4
Column 2 = 3.66667

WHY:
Column 0: (4 + 8 + 5) / 3 = 5.66667
Column 1: (2 + 1 + 9) / 3 = 4
Column 2: (6 + 3 + 2) / 3 = 3.66667

TIME COMPLEXITY: O(rows * cols)
WHY: Every element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only a fixed number of variables are used.
*/

// Find the maximum element of every column.

/*
ALGORITHM:
1. Select the current column.
2. Initialize maximum = INT_MIN.
3. Traverse all rows of that column.
4. Update maximum if a larger element is found.
5. Print the column maximum.

PATTERN:
Column-wise Running Maximum.

FAST RECALL:
Reset maximum = INT_MIN for every new column.
maximum = max(maximum, matrix[i][j]).
*/

void columnMaximum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nColumn Maximum:\n";

    for (int j = 0; j < cols; j++)
    {
        int maximum = INT_MIN;

        for (int i = 0; i < rows; i++)
        {
            maximum = max(maximum, matrix[i][j]);
        }

        cout << "Column " << j << " = " << maximum << '\n';
    }
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column 0 = 8
Column 1 = 9
Column 2 = 6

WHY:
Column 0: max(4, 8, 5) = 8
Column 1: max(2, 1, 9) = 9
Column 2: max(6, 3, 2) = 6

TIME COMPLEXITY: O(rows * cols)
WHY: Every element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only one maximum variable and loop variables are used.
*/

// Find the minimum element of every column.

/*
ALGORITHM:
1. Select the current column.
2. Initialize minimum = INT_MAX.
3. Traverse all rows of that column.
4. Update minimum if a smaller element is found.
5. Print the column minimum.

PATTERN:
Column-wise Running Minimum.

FAST RECALL:
Reset minimum = INT_MAX for every new column.
minimum = min(minimum, matrix[i][j]).
*/

void columnMinimum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nColumn Minimum:\n";

    for (int j = 0; j < cols; j++)
    {
        int minimum = INT_MAX;

        for (int i = 0; i < rows; i++)
        {
            minimum = min(minimum, matrix[i][j]);
        }

        cout << "Column " << j << " = " << minimum << '\n';
    }
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column 0 = 4
Column 1 = 1
Column 2 = 2

WHY:
Column 0: min(4, 8, 5) = 4
Column 1: min(2, 1, 9) = 1
Column 2: min(6, 3, 2) = 2

TIME COMPLEXITY: O(rows * cols)
WHY: Every element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only one minimum variable and loop variables are used.
*/

// Find the column having the maximum sum.

/*
ALGORITHM:
1. Initialize bestColumn = -1.
2. Initialize bestSum = LLONG_MIN.
3. Calculate the sum of the current column.
4. Compare currentSum with bestSum.
5. If currentSum is greater:
      Update bestSum.
      Update bestColumn.
6. Repeat for all columns.

PATTERN:
Running Best Candidate Selection.

FAST RECALL:
Calculate current column sum.
Compare currentSum > bestSum.
Update both bestSum and bestColumn.

IMPORTANT:
bestSum must be initialized outside the outer loop.
If sums are equal, the first matching column is retained.
*/

void columnWithMaximumSum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int bestColumn = -1;
    long long bestSum = LLONG_MIN;

    for (int j = 0; j < cols; j++)
    {
        long long currentSum = 0;

        for (int i = 0; i < rows; i++)
        {
            currentSum += matrix[i][j];
        }

        if (currentSum > bestSum)
        {
            bestSum = currentSum;
            bestColumn = j;
        }
    }

    cout << "\nColumn With Maximum Sum : " << bestColumn;
    cout << "\nMaximum Sum             : " << bestSum << '\n';
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column With Maximum Sum : 0
Maximum Sum             : 17

WHY:
Column sums = 17, 12, 11.
17 is the largest sum.
Therefore, column index 0 is selected.

TIME COMPLEXITY: O(rows * cols)
WHY: Every element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only currentSum, bestSum and bestColumn are maintained.
*/

// Find the column having the minimum sum.

/*
ALGORITHM:
1. Initialize bestColumn = -1.
2. Initialize bestSum = LLONG_MAX.
3. Calculate the sum of the current column.
4. Compare currentSum with bestSum.
5. If currentSum is smaller:
      Update bestSum.
      Update bestColumn.
6. Repeat for all columns.

PATTERN:
Running Best Candidate Selection.

FAST RECALL:
Calculate current column sum.
Compare currentSum < bestSum.
Update both bestSum and bestColumn.

IMPORTANT:
bestSum must be initialized outside the outer loop.
If sums are equal, the first matching column is retained.
*/

void columnWithMinimumSum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int bestColumn = -1;
    long long bestSum = LLONG_MAX;

    for (int j = 0; j < cols; j++)
    {
        long long currentSum = 0;

        for (int i = 0; i < rows; i++)
        {
            currentSum += matrix[i][j];
        }

        if (currentSum < bestSum)
        {
            bestSum = currentSum;
            bestColumn = j;
        }
    }

    cout << "\nColumn With Minimum Sum : " << bestColumn;
    cout << "\nMinimum Sum             : " << bestSum << '\n';
}

/*
EXAMPLE:

Input Matrix:
    4  2  6
    8  1  3
    5  9  2

Output:
Column With Minimum Sum : 2
Minimum Sum             : 11

WHY:
Column sums = 17, 12, 11.
11 is the smallest sum.
Therefore, column index 2 is selected.

TIME COMPLEXITY: O(rows * cols)
WHY: Every element is visited once.

SPACE COMPLEXITY: O(1)
WHY: Only currentSum, bestSum and bestColumn are maintained.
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

    printColumns(matrix);
    columnSum(matrix);
    columnAverage(matrix);
    columnMaximum(matrix);
    columnMinimum(matrix);
    columnWithMaximumSum(matrix);
    columnWithMinimumSum(matrix);

    return 0;
}

/*
REVISION NOTES

PATTERN RECOGNITION:

1. Print Columns:
   Fix j, traverse i.

2. Column Sum:
   sum = 0 inside outer loop.
   sum += matrix[i][j].

3. Column Average:
   average = columnSum / rows.

4. Column Maximum:
   maximum = INT_MIN.
   maximum = max(maximum, matrix[i][j]).

5. Column Minimum:
   minimum = INT_MAX.
   minimum = min(minimum, matrix[i][j]).

6. Column With Maximum Sum:
   Calculate currentSum.
   Compare currentSum > bestSum.
   Update bestSum and bestColumn.

7. Column With Minimum Sum:
   Calculate currentSum.
   Compare currentSum < bestSum.
   Update bestSum and bestColumn.

DRY RUN:

Example Matrix (3 x 3):

    4  2  6
    8  1  3
    5  9  2

COLUMN 0:
    4
    8
    5

    Sum = 4 + 8 + 5 = 17
    Average = 17 / 3 = 5.6667
    Maximum = 8
    Minimum = 4

COLUMN 1:
    2
    1
    9

    Sum = 2 + 1 + 9 = 12
    Average = 12 / 3 = 4
    Maximum = 9
    Minimum = 1

COLUMN 2:
    6
    3
    2

    Sum = 6 + 3 + 2 = 11
    Average = 11 / 3 = 3.6667
    Maximum = 6
    Minimum = 2

BEST COLUMN SELECTION:

Maximum Sum:
Column 0 -> 17
Column 1 -> 12
Column 2 -> 11

Best Column = 0
Best Sum = 17

Minimum Sum:
Column 0 -> 17
Column 1 -> 12
Column 2 -> 11

Best Column = 2
Best Sum = 11

SAMPLE INPUT:

3 3
4 2 6
8 1 3
5 9 2

SAMPLE OUTPUT:

Columns:
Column 0 : 4 8 5
Column 1 : 2 1 9
Column 2 : 6 3 2

Column Sum:
Column 0 = 17
Column 1 = 12
Column 2 = 11

Column Average:
Column 0 = 5.66667
Column 1 = 4
Column 2 = 3.66667

Column Maximum:
Column 0 = 8
Column 1 = 9
Column 2 = 6

Column Minimum:
Column 0 = 4
Column 1 = 1
Column 2 = 2

Column With Maximum Sum : 0
Maximum Sum             : 17

Column With Minimum Sum : 2
Minimum Sum             : 11

TIME COMPLEXITY:

printColumns()             : O(rows * cols)
columnSum()                : O(rows * cols)
columnAverage()            : O(rows * cols)
columnMaximum()            : O(rows * cols)
columnMinimum()            : O(rows * cols)
columnWithMaximumSum()     : O(rows * cols)
columnWithMinimumSum()     : O(rows * cols)

WHY:
Every function visits every matrix element exactly once.

SPACE COMPLEXITY:

O(1) Auxiliary Space per function.

WHY:
Only a fixed number of tracking variables and loop
variables are used. No additional matrix is created.

IMPORTANT OBSERVATIONS:

1. Row operations and column operations use the same
   underlying aggregation logic.

2. The difference is loop order:
   Row-wise    -> i outer, j inner.
   Column-wise -> j outer, i inner.

3. Column-specific variables must be initialized
   inside the outer column loop.

4. bestSum must be initialized outside the outer loop
   because it tracks results across all columns.

5. Column average divides by rows, not cols.

6. Column indices are zero-based.

7. Using > and < retains the first column when sums tie.
   Use >= and <= to retain the last matching column.

8. Use long long for accumulated sums.

9. This implementation assumes a non-empty,
   rectangular matrix.
*/
