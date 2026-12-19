
/*
Question:
Given an m x n matrix where:

1. Each row is sorted in non-increasing order.
2. Each column is sorted in non-increasing order.

Count the total number of negative numbers.

Input:
matrix = {
    { 4,  3,  2, -1},
    { 3,  2,  1, -1},
    { 1,  1, -1, -2},
    {-1, -1, -2, -3}
}

Output:
8

Approach:
Staircase Counting.

Start from the bottom-left corner.

If current element is negative:
    All elements to its right in the same row
    are also negative.
    Add (cols - col) to count and move up.

If current element is non-negative:
    All elements above it in the same column
    are also non-negative.
    Move right.
*/

#include <iostream>
#include <vector>
using namespace std;

int countNegatives(vector<vector<int>> &matrix)
{
    if (matrix.empty() || matrix[0].empty())
    {
        return 0;
    }

    int rows = matrix.size();
    int cols = matrix[0].size();

    int row = rows - 1;
    int col = 0;

    int count = 0;

    while (row >= 0 && col < cols)
    {
        if (matrix[row][col] < 0)
        {
            count += cols - col;
            row--;
        }
        else
        {
            col++;
        }
    }

    return count;
}

int main()
{
    vector<vector<int>> matrix = {
        { 4,  3,  2, -1},
        { 3,  2,  1, -1},
        { 1,  1, -1, -2},
        {-1, -1, -2, -3}
    };

    cout << countNegatives(matrix);

    return 0;
}

/*
Pattern Used:
Staircase Traversal / Counting in a Sorted Matrix.

Step-by-Step Algorithm:
1. Handle an empty matrix.
2. Calculate rows and columns.
3. Start from bottom-left:
   row = rows - 1
   col = 0
4. If current element < 0:
   - Count all elements from current column
     to the last column.
   - Add cols - col to count.
   - Move one row up.
5. Otherwise:
   - Move one column right.
6. Stop when row < 0 or col >= cols.
7. Return count.

Dry Run:
matrix = {
    { 4,  3,  2, -1},
    { 3,  2,  1, -1},
    { 1,  1, -1, -2},
    {-1, -1, -2, -3}
}

Initial:
row = 3, col = 0, count = 0

Step 1:
matrix[3][0] = -1
Negative elements in this row = 4 - 0 = 4
count = 4
row = 2

Step 2:
matrix[2][0] = 1
Non-negative.
Move right.
col = 1

Step 3:
matrix[2][1] = 1
Non-negative.
Move right.
col = 2

Step 4:
matrix[2][2] = -1
Negative elements in this row = 4 - 2 = 2
count = 6
row = 1

Step 5:
matrix[1][2] = 1
Non-negative.
Move right.
col = 3

Step 6:
matrix[1][3] = -1
Negative elements in this row = 4 - 3 = 1
count = 7
row = 0

Step 7:
matrix[0][3] = -1
Negative elements in this row = 4 - 3 = 1
count = 8
row = -1

Loop ends.

Return 8.

Time Complexity:
O(rows + cols)

Each movement either decreases row or increases col.

Space Complexity:
O(1)

Important:
1. Rows and columns must both be sorted
   in non-increasing order.
2. Negative means strictly less than zero.
3. Zero is not negative.
4. If current element is negative, count the
   entire suffix of that row.
5. Empty matrix returns 0.

Learning:
Sorted matrix properties allow us to count
multiple elements in one operation instead
of checking every individual element.
*/
