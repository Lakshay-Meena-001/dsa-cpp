
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

/*
TOPIC: MATRIX ROW OPERATIONS

PATTERN USED:
- Row-wise Traversal
- Running Aggregation
- Running Maximum / Minimum
- Best Candidate Selection

CORE APPROACH:
Process one complete row at a time.
The outer loop selects the current row.
The inner loop processes all columns of that row.

After completing a row, calculate or update its result.

IMPORTANT:
For row operations, keep the row fixed and move across columns.

*/

// Print every row separately.

/*
ALGORITHM:
1. Traverse each row using i.
2. Print the current row index.
3. Traverse its columns using j.
4. Print all elements of the current row.
5. Move to the next row.

PATTERN:
Row-wise traversal.

FAST RECALL:
Fix row (i), move through columns (j).
*/

void printRows(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nRows:\n";

    for (int i = 0; i < rows; i++)
    {
        cout << "Row " << i << " : ";

        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i][j] << " ";
        }

        cout << '\n';
    }
}

// Calculate the sum of every row.

/*
ALGORITHM:
1. Select the current row using i.
2. Initialize sum = 0 for that row.
3. Traverse all columns.
4. Add every element to sum.
5. Print the row sum.
6. Reset sum for the next row.

PATTERN:
Row-wise Accumulation.

FAST RECALL:
Initialize sum inside the outer loop.
This ensures every row gets its own independent sum.
*/

void rowSum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nRow Sum:\n";

    for (int i = 0; i < rows; i++)
    {
        long long sum = 0;

        for (int j = 0; j < cols; j++)
        {
            sum += matrix[i][j];
        }

        cout << "Row " << i << " = " << sum << '\n';
    }
}

// Calculate the average of every row.

/*
ALGORITHM:
1. Select the current row.
2. Calculate the sum of its elements.
3. Divide the sum by the number of columns.
4. Print the average.
5. Repeat for remaining rows.

PATTERN:
Row-wise Accumulation + Average Calculation.

FAST RECALL:
Row Average = Current Row Sum / cols.

IMPORTANT:
Use double division to preserve decimal values.
*/

void rowAverage(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nRow Average:\n";

    for (int i = 0; i < rows; i++)
    {
        long long sum = 0;

        for (int j = 0; j < cols; j++)
        {
            sum += matrix[i][j];
        }

        double average = static_cast<double>(sum) / cols;

        cout << "Row " << i << " = " << average << '\n';
    }
}

// Find the maximum element of every row.

/*
ALGORITHM:
1. Select the current row.
2. Initialize maximum = INT_MIN.
3. Traverse every column of that row.
4. Update maximum whenever a larger element is found.
5. Print the row maximum.

PATTERN:
Row-wise Running Maximum.

FAST RECALL:
Reset maximum = INT_MIN for every new row.
*/

void rowMaximum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nRow Maximum:\n";

    for (int i = 0; i < rows; i++)
    {
        int maximum = INT_MIN;

        for (int j = 0; j < cols; j++)
        {
            maximum = max(maximum, matrix[i][j]);
        }

        cout << "Row " << i << " = " << maximum << '\n';
    }
}

// Find the minimum element of every row.

/*
ALGORITHM:
1. Select the current row.
2. Initialize minimum = INT_MAX.
3. Traverse every column of that row.
4. Update minimum whenever a smaller element is found.
5. Print the row minimum.

PATTERN:
Row-wise Running Minimum.

FAST RECALL:
Reset minimum = INT_MAX for every new row.
*/

void rowMinimum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\nRow Minimum:\n";

    for (int i = 0; i < rows; i++)
    {
        int minimum = INT_MAX;

        for (int j = 0; j < cols; j++)
        {
            minimum = min(minimum, matrix[i][j]);
        }

        cout << "Row " << i << " = " << minimum << '\n';
    }
}

// Find the row having the maximum sum.

/*
ALGORITHM:
1. Initialize bestRow = -1 and bestSum = LLONG_MIN.
2. Calculate the sum of the current row.
3. Compare currentSum with bestSum.
4. If currentSum is greater:
      Update bestSum.
      Update bestRow.
5. Repeat for all rows.
6. Return the row index and its sum.

PATTERN:
Running Best Candidate Selection.

FAST RECALL:
Calculate current row sum.
Compare it with the best sum found so far.
Update both row index and best sum together.

IMPORTANT:
Use LLONG_MIN because row sums are stored in long long.
If sums are equal, this implementation keeps the first row.
*/

void rowWithMaximumSum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int bestRow = -1;
    long long bestSum = LLONG_MIN;

    for (int i = 0; i < rows; i++)
    {
        long long currentSum = 0;

        for (int j = 0; j < cols; j++)
        {
            currentSum += matrix[i][j];
        }

        if (currentSum > bestSum)
        {
            bestSum = currentSum;
            bestRow = i;
        }
    }

    cout << "\nRow With Maximum Sum : " << bestRow;
    cout << "\nMaximum Sum          : " << bestSum << '\n';
}

// Find the row having the minimum sum.

/*
ALGORITHM:
1. Initialize bestRow = -1 and bestSum = LLONG_MAX.
2. Calculate the sum of the current row.
3. Compare currentSum with bestSum.
4. If currentSum is smaller:
      Update bestSum.
      Update bestRow.
5. Repeat for all rows.
6. Return the row index and its sum.

PATTERN:
Running Best Candidate Selection.

FAST RECALL:
Calculate current row sum.
Compare it with the smallest sum found so far.
Update both row index and best sum together.

IMPORTANT:
If sums are equal, this implementation keeps the first row.
*/

void rowWithMinimumSum(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int bestRow = -1;
    long long bestSum = LLONG_MAX;

    for (int i = 0; i < rows; i++)
    {
        long long currentSum = 0;

        for (int j = 0; j < cols; j++)
        {
            currentSum += matrix[i][j];
        }

        if (currentSum < bestSum)
        {
            bestSum = currentSum;
            bestRow = i;
        }
    }

    cout << "\nRow With Minimum Sum : " << bestRow;
    cout << "\nMinimum Sum          : " << bestSum << '\n';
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

    cout << "Enter matrix:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    rowSum(matrix);
    rowAverage(matrix);
    rowMaximum(matrix);
    rowMinimum(matrix);
    rowWithMaximumSum(matrix);
    rowWithMinimumSum(matrix);
    printRows(matrix);

    return 0;
}

/*
REVISION NOTES

PATTERN RECOGNITION:

1. Print Rows:
   Fix i, traverse j.

2. Row Sum:
   sum = 0 inside outer loop.
   sum += matrix[i][j].

3. Row Average:
   average = rowSum / cols.

4. Row Maximum:
   maximum = INT_MIN inside outer loop.
   maximum = max(maximum, matrix[i][j]).

5. Row Minimum:
   minimum = INT_MAX inside outer loop.
   minimum = min(minimum, matrix[i][j]).

6. Row With Maximum Sum:
   Calculate currentSum.
   Compare currentSum > bestSum.
   Update bestSum and bestRow.

7. Row With Minimum Sum:
   Calculate currentSum.
   Compare currentSum < bestSum.
   Update bestSum and bestRow.

DRY RUN:

Example Matrix (3 x 3):

    4   2   6
    8   1   3
    5   9   2

ROW SUM:

Row 0: 4 + 2 + 6 = 12
Row 1: 8 + 1 + 3 = 12
Row 2: 5 + 9 + 2 = 16

ROW AVERAGE:

Row 0: 12 / 3 = 4.00
Row 1: 12 / 3 = 4.00
Row 2: 16 / 3 = 5.33

ROW MAXIMUM:

Row 0: max(4, 2, 6) = 6
Row 1: max(8, 1, 3) = 8
Row 2: max(5, 9, 2) = 9

ROW MINIMUM:

Row 0: min(4, 2, 6) = 2
Row 1: min(8, 1, 3) = 1
Row 2: min(5, 9, 2) = 2

ROW WITH MAXIMUM SUM:

Initial bestSum = LLONG_MIN
Initial bestRow = -1

Row 0:
currentSum = 12
12 > LLONG_MIN
bestSum = 12, bestRow = 0

Row 1:
currentSum = 12
12 > 12 is false
No update.

Row 2:
currentSum = 16
16 > 12 is true
bestSum = 16, bestRow = 2

Result: Row 2, Sum = 16.

ROW WITH MINIMUM SUM:

Initial bestSum = LLONG_MAX
Initial bestRow = -1

Row 0:
currentSum = 12
12 < LLONG_MAX
bestSum = 12, bestRow = 0

Row 1:
currentSum = 12
12 < 12 is false
No update.

Row 2:
currentSum = 16
16 < 12 is false
No update.

Result: Row 0, Sum = 12.

SAMPLE INPUT:

3 3
4 2 6
8 1 3
5 9 2

SAMPLE OUTPUT:

Row Sum:
Row 0 = 12
Row 1 = 12
Row 2 = 16

Row Average:
Row 0 = 4
Row 1 = 4
Row 2 = 5.33333

Row Maximum:
Row 0 = 6
Row 1 = 8
Row 2 = 9

Row Minimum:
Row 0 = 2
Row 1 = 1
Row 2 = 2

Row With Maximum Sum : 2
Maximum Sum          : 16

Row With Minimum Sum : 0
Minimum Sum          : 12

TIME COMPLEXITY:

printRows()           : O(rows * cols)
rowSum()              : O(rows * cols)
rowAverage()          : O(rows * cols)
rowMaximum()          : O(rows * cols)
rowMinimum()          : O(rows * cols)
rowWithMaximumSum()   : O(rows * cols)
rowWithMinimumSum()   : O(rows * cols)

WHY:
Every function visits every matrix element once.

SPACE COMPLEXITY:

O(1) Auxiliary Space per function.

WHY:
Only loop variables and a fixed number of tracking
variables are used. No additional matrix is created.

IMPORTANT OBSERVATIONS:

1. Initialize row-specific variables inside the outer loop.
   Otherwise, previous row values can affect the next row.

2. Initialize bestSum outside the outer loop because
   it must remember the best result across all rows.

3. currentSum resets for every row.
   bestSum persists across all rows.

4. Row indices are zero-based.
   Row 0 means the first row.

5. Equal sums:
   Using > and < keeps the first matching row.
   Use >= or <= if the last matching row is required.

6. Row sums can be negative.
   Never initialize bestSum to 0 for maximum/minimum
   row selection. Use LLONG_MIN or LLONG_MAX.

7. This implementation assumes a non-empty rectangular
   matrix.

*/
