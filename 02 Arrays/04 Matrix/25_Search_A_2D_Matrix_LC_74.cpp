
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
25_Search_A_2D_Matrix_LC_74.cpp

Pattern:
Binary Search on Flattened Matrix

Approach:
Treat the 2D matrix as a sorted 1D array.
Apply Binary Search and convert each 1D index
back into its corresponding 2D coordinates.

Core Idea:
For a matrix with rows and cols:

Row = mid / cols
Col = mid % cols

Time Complexity:
O(log(rows x cols))

Auxiliary Space:
O(1)

Learning:
1. Flatten Matrix Concept
2. 1D Index to 2D Coordinates
3. Binary Search
*/

bool searchMatrix(const vector<vector<int>> &matrix, int target)
{
    /*
    Step 1: Calculate matrix dimensions.

    Handle an empty matrix or empty rows
    before accessing matrix elements.
    */

    int rows = matrix.size();

    if (rows == 0 || matrix[0].empty())
    {
        return false;
    }

    int cols = matrix[0].size();

    /*
    Step 2: Initialize Binary Search boundaries.

    The matrix contains rows x cols elements.
    Their virtual 1D indices range from
    0 to rows x cols - 1.
    */

    int low = 0;
    int high = rows * cols - 1;

    /*
    Step 3: Apply Binary Search.

    Calculate the middle index and convert
    it into the corresponding matrix position.
    */

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        /*
        Convert virtual 1D index into 2D coordinates.

        row = mid / cols
        col = mid % cols
        */

        int row = mid / cols;
        int col = mid % cols;

        if (matrix[row][col] == target)
        {
            return true;
        }

        /*
        If the current element is smaller,
        search the right half.
        */

        if (matrix[row][col] < target)
        {
            low = mid + 1;
        }

        /*
        If the current element is greater,
        search the left half.
        */

        else
        {
            high = mid - 1;
        }
    }

    return false;
}

/*
Example:

Input:

3 4
1 3 5 7
10 11 16 20
23 30 34 60
3

Output:
True

Explanation:

The matrix can be viewed as:

Index:   0  1  2  3  4   5   6   7   8   9  10  11
Value:   1  3  5  7  10  11  16  20  23  30  34  60

Target = 3

Binary Search finds target at index 1.

Convert index 1 into matrix coordinates:

row = 1 / 4 = 0
col = 1 % 4 = 1

Therefore:
matrix[0][1] = 3
*/

/*
Dry Run:

Matrix:

1   3   5   7
10  11  16  20
23  30  34  60

Target = 16

Initial:
low = 0
high = 11

Iteration 1:

mid = 0 + (11 - 0) / 2
mid = 5

row = 5 / 4 = 1
col = 5 % 4 = 1

matrix[1][1] = 11

11 < 16

Update:
low = 6

Iteration 2:

mid = 6 + (11 - 6) / 2
mid = 8

row = 8 / 4 = 2
col = 8 % 4 = 0

matrix[2][0] = 23

23 > 16

Update:
high = 7

Iteration 3:

mid = 6 + (7 - 6) / 2
mid = 6

row = 6 / 4 = 1
col = 6 % 4 = 2

matrix[1][2] = 16

Target found.

Return true.
*/

/*
Pattern Recognition:

Use flattened Binary Search when:

1. Every row is sorted.
2. The first element of each row is greater
   than the last element of the previous row.

Fast Recall:

Total Elements = rows x cols

1D Index to 2D:

row = mid / cols
col = mid % cols

2D to 1D:

index = row x cols + col


Complexity Analysis:

Total elements = rows x cols.

Binary Search reduces the search space
by half in every iteration.

Time Complexity:
O(log(rows x cols))

Auxiliary Space:
O(1)

No additional array or matrix is created.


Edge Cases:

1. Target exists at the first position.
2. Target exists at the last position.
3. Target does not exist.
4. Matrix contains one row.
5. Matrix contains one column.
6. Matrix is empty.
7. Target is smaller than all elements.
8. Target is greater than all elements.


Common Mistakes:

1. Using rows instead of cols in index conversion.
2. Setting high = rows * cols instead of rows * cols - 1.
3. Forgetting the empty matrix check.
4. Updating low and high incorrectly.
5. Applying this approach to LC 240, where
   the entire matrix is not globally sorted.


Revision Notes:

1. Imagine the matrix as a sorted 1D array.
2. Apply normal Binary Search.
3. Convert mid into row and column.
4. Compare the matrix element with target.
5. Adjust the search boundaries.
6. Return true when found, otherwise false.
*/

int main()
{
    int rows, cols;

    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        cout << "False" << '\n';
        return 0;
    }

    vector<vector<int>> matrix(rows, vector<int>(cols));

    /*
    Read matrix elements row by row.
    */

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    int target;
    cin >> target;

    cout << (searchMatrix(matrix, target) ? "True" : "False") << '\n';

    return 0;
}
