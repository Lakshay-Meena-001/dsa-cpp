
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

/*
TOPIC: MATRIX BASIC STATISTICS

PATTERN USED:
- Matrix Traversal
- Running Maximum / Minimum
- Accumulation
- Conditional Counting

CORE APPROACH:
Traverse every matrix element using nested loops.
Maintain a variable that stores the required result.
Update that variable based on the current element.

IMPORTANT:
All six operations use the same traversal structure.
Only the initialization and update condition change.
*/

// Find the largest element in the matrix.

/*
ALGORITHM:
1. Initialize largest = INT_MIN.
2. Visit every matrix element.
3. If current element > largest, update largest.
4. Return largest.

PATTERN:
Running Maximum.

FAST RECALL:
Initialize with INT_MIN.
Update only when a bigger element is found.
*/

int largestElement(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int largest = INT_MIN;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix[i][j] > largest)
            {
                largest = matrix[i][j];
            }
        }
    }

    return largest;
}

// Find the smallest element in the matrix.

/*
ALGORITHM:
1. Initialize smallest = INT_MAX.
2. Visit every matrix element.
3. If current element < smallest, update smallest.
4. Return smallest.

PATTERN:
Running Minimum.

FAST RECALL:
Initialize with INT_MAX.
Update only when a smaller element is found.
*/

int smallestElement(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int smallest = INT_MAX;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix[i][j] < smallest)
            {
                smallest = matrix[i][j];
            }
        }
    }

    return smallest;
}

// Calculate the sum of all matrix elements.

/*
ALGORITHM:
1. Initialize sum = 0.
2. Visit every matrix element.
3. Add current element to sum.
4. Return sum.

PATTERN:
Accumulation.

FAST RECALL:
sum += matrix[i][j];

Use long long to support a larger total sum.
*/

long long sumOfElements(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    long long sum = 0;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            sum += matrix[i][j];
        }
    }

    return sum;
}

// Calculate the average of all matrix elements.

/*
ALGORITHM:
1. Calculate total number of elements = rows * cols.
2. Calculate sum using sumOfElements().
3. Divide sum by total number of elements.
4. Return the result as double.

PATTERN:
Aggregation + Mathematical Calculation.

FAST RECALL:
Average = Total Sum / Total Elements.

IMPORTANT:
Use floating-point division to preserve decimal values.
*/

double averageOfElements(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    long long totalElements = 1LL * rows * cols;
    long long sum = sumOfElements(matrix);

    return static_cast<double>(sum) / totalElements;
}

// Count even elements in the matrix.

/*
ALGORITHM:
1. Initialize count = 0.
2. Visit every matrix element.
3. Check current element % 2 == 0.
4. If true, increment count.
5. Return count.

PATTERN:
Conditional Counting.

FAST RECALL:
Even number -> remainder is 0 when divided by 2.
*/

int countEvenElements(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int count = 0;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix[i][j] % 2 == 0)
            {
                count++;
            }
        }
    }

    return count;
}

// Count odd elements in the matrix.

/*
ALGORITHM:
1. Initialize count = 0.
2. Visit every matrix element.
3. Check current element % 2 != 0.
4. If true, increment count.
5. Return count.

PATTERN:
Conditional Counting.

FAST RECALL:
Odd number -> remainder is not 0 when divided by 2.
*/

int countOddElements(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int count = 0;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix[i][j] % 2 != 0)
            {
                count++;
            }
        }
    }

    return count;
}

int main()
{
    int rows, cols;

    cout << "Enter number of rows and columns: ";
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

    cout << "\nLargest Element : " << largestElement(matrix);
    cout << "\nSmallest Element: " << smallestElement(matrix);
    cout << "\nSum             : " << sumOfElements(matrix);
    cout << "\nAverage         : " << averageOfElements(matrix);
    cout << "\nEven Count      : " << countEvenElements(matrix);
    cout << "\nOdd Count       : " << countOddElements(matrix);

    cout << '\n';

    return 0;
}

/*
REVISION NOTES

PATTERN RECOGNITION:

1. Running Maximum:
   largest = INT_MIN
   if (x > largest) largest = x;

2. Running Minimum:
   smallest = INT_MAX
   if (x < smallest) smallest = x;

3. Accumulation:
   sum = 0
   sum += x;

4. Average:
   sum / totalElements

5. Conditional Counting:
   if (condition) count++;

DRY RUN:

Example Matrix (3 x 2):

    4   7
    2   9
    6   3

Traversal sequence:
4 -> 7 -> 2 -> 9 -> 6 -> 3

LARGEST ELEMENT:

Initial largest = INT_MIN

4 -> largest = 4
7 -> largest = 7
2 -> No update
9 -> largest = 9
6 -> No update
3 -> No update

Result = 9

SMALLEST ELEMENT:

Initial smallest = INT_MAX

4 -> smallest = 4
7 -> No update
2 -> smallest = 2
9 -> No update
6 -> No update
3 -> No update

Result = 2

SUM:

Initial sum = 0

0 + 4 = 4
4 + 7 = 11
11 + 2 = 13
13 + 9 = 22
22 + 6 = 28
28 + 3 = 31

Result = 31

AVERAGE:

Total Elements = 3 * 2 = 6
Total Sum = 31

Average = 31 / 6
        = 5.166666...

Result = 5.166667 approximately.

EVEN COUNT:

4 -> Even -> count = 1
7 -> Odd
2 -> Even -> count = 2
9 -> Odd
6 -> Even -> count = 3
3 -> Odd

Result = 3

ODD COUNT:

4 -> Even
7 -> Odd -> count = 1
2 -> Even
9 -> Odd -> count = 2
6 -> Even
3 -> Odd -> count = 3

Result = 3

SAMPLE INPUT:

3 2
4 7
2 9
6 3

SAMPLE OUTPUT:

Largest Element : 9
Smallest Element: 2
Sum             : 31
Average         : 5.16667
Even Count      : 3
Odd Count       : 3

TIME COMPLEXITY:

largestElement()       : O(rows * cols)
smallestElement()      : O(rows * cols)
sumOfElements()        : O(rows * cols)
averageOfElements()    : O(rows * cols)
countEvenElements()    : O(rows * cols)
countOddElements()     : O(rows * cols)

WHY:
Each function visits all matrix elements exactly once.

averageOfElements() calls sumOfElements(), which performs
another complete traversal. Its overall complexity remains
O(rows * cols).

SPACE COMPLEXITY:

O(1) Auxiliary Space per function.

WHY:
Only a fixed number of variables are used.
No additional matrix or data structure is created.

IMPORTANT OBSERVATIONS:

1. INT_MIN allows maximum calculation even when all
   matrix elements are negative.

2. INT_MAX allows minimum calculation even when all
   matrix elements are positive.

3. Integer division removes the decimal portion.
   Convert to double before division.

4. Negative odd numbers also satisfy x % 2 != 0.

5. Even Count + Odd Count = Total Elements.

6. Use long long for sum to reduce overflow risk.

7. This implementation assumes a non-empty rectangular
   matrix. Validate input before calling these functions.
*/
