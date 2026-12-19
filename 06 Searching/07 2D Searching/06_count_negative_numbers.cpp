
#include <iostream>
#include <vector>
using namespace std;

int countNegatives(vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int row = rows - 1;
    int col = 0;

    int count = 0;

    while (row >= 0 && col < cols)
    {
        if (matrix[row][col] < 0)
        {
            // Current element and all elements to its right
            // are negative in this row.
            count += cols - col;

            // Move to the row above.
            row--;
        }
        else
        {
            // Current element and elements above it
            // are non-negative in this column.
            col++;
        }
    }

    return count;
}

int main()
{
    vector<vector<int>> matrix = {
        {4, 3, 2, -1},
        {3, 2, 1, -1},
        {1, 1, -1, -2},
        {-1, -1, -2, -3}};

    cout << "Total negative numbers: "
         << countNegatives(matrix);

    return 0;
}

/*
PATTERN:
Staircase Traversal / Sorted Matrix Counting

ALGORITHM:
1. Start from bottom-left.
2. If current element is negative:
   - Count all elements to its right.
   - Move one row up.
3. Otherwise:
   - Move one column right.
4. Stop when row < 0 or col == cols.

DRY RUN:
Matrix:
 4   3   2  -1
 3   2   1  -1
 1   1  -1  -2
-1  -1  -2  -3

Start at (3,0) = -1
Count += 4 -> count = 4
Move up.

(2,0) = 1
Move right.

(2,1) = 1
Move right.

(2,2) = -1
Count += 4 - 2 = 2 -> count = 6
Move up.

(1,2) = 1
Move right.

(1,3) = -1
Count += 4 - 3 = 1 -> count = 7
Move up.

(0,3) = -1
Count += 4 - 3 = 1 -> count = 8

OUTPUT: 8

TIME COMPLEXITY:
O(rows + cols)

SPACE COMPLEXITY:
O(1)
*/
