
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
26_Search_A_2D_Matrix_II_LC_240.cpp

Pattern:
Matrix Elimination

Approach:
Start searching from the top-right corner.
If current element is greater than target,
move left. Otherwise, move down.

Core Idea:
Every comparison eliminates either one complete
row or one complete column from consideration.

Time Complexity:
O(rows + cols)

Auxiliary Space:
O(1)

Learning:
1. Row and Column Sorted Matrix
2. Matrix Elimination
3. Top-Right Corner Traversal
*/

bool searchMatrix(const vector<vector<int>> &matrix, int target)
{
    /*
    Step 1: Calculate matrix dimensions.

    Handle an empty matrix before accessing elements.
    */

    int rows = matrix.size();

    if (rows == 0 || matrix[0].empty())
    {
        return false;
    }

    int cols = matrix[0].size();

    /*
    Step 2: Start from the top-right corner.

    This position provides two useful directions:
    Left contains smaller elements.
    Down contains larger elements.
    */

    int row = 0;
    int col = cols - 1;

    /*
    Step 3: Apply Matrix Elimination.

    Continue while the current position
    remains inside the matrix.
    */

    while (row < rows && col >= 0)
    {
        int current = matrix[row][col];

        // Target found.

        if (current == target)
        {
            return true;
        }

        /*
        Current element is greater than target.

        Every element below it in this column
        is also greater, so eliminate this column.
        */

        if (current > target)
        {
            col--;
        }

        /*
        Current element is smaller than target.

        Every element to its left in this row
        is also smaller, so eliminate this row.
        */

        else
        {
            row++;
        }
    }

    return false;
}

/*
Example:

Input:

5 5
1 4 7 11 15
2 5 8 12 19
3 6 9 16 22
10 13 14 17 24
18 21 23 26 30
5

Output:
True
*/

/*
Dry Run:

Matrix:

1   4   7   11  15
2   5   8   12  19
3   6   9   16  22
10  13  14  17  24
18  21  23  26  30

Target = 5

Start:
row = 0
col = 4

Iteration 1:

current = matrix[0][4] = 15

15 > 5
Move left.

col = 3

Iteration 2:

current = matrix[0][3] = 11

11 > 5
Move left.

col = 2

Iteration 3:

current = matrix[0][2] = 7

7 > 5
Move left.

col = 1

Iteration 4:

current = matrix[0][1] = 4

4 < 5
Move down.

row = 1

Iteration 5:

current = matrix[1][1] = 5

Target found.

Return true.
*/

/*
Pattern Recognition:

Use Matrix Elimination when:

1. Every row is sorted in ascending order.
2. Every column is sorted in ascending order.
3. The complete matrix is not necessarily
   globally sorted.

Fast Recall:

Start at top-right:

current > target:
Move LEFT.

current < target:
Move DOWN.

Start at bottom-left alternative:

current > target:
Move UP.

current < target:
Move RIGHT.


Complexity Analysis:

Each movement eliminates one row or one column.

At most:
(rows - 1) downward movements.
(cols - 1) leftward movements.

Time Complexity:
O(rows + cols)

Auxiliary Space:
O(1)

No additional matrix or data structure is required.


Edge Cases:

1. Target exists at the first position.
2. Target exists at the last position.
3. Target does not exist.
4. Matrix contains one row.
5. Matrix contains one column.
6. Target is smaller than all elements.
7. Target is greater than all elements.
8. Empty matrix.


Common Mistakes:

1. Assuming the entire matrix is globally sorted.
2. Starting from a corner without understanding
   the sorted directions.
3. Moving down when current is greater than target.
4. Moving left when current is smaller than target.
5. Using incorrect loop boundary conditions.


Revision Notes:

1. Start from the top-right corner.
2. Compare the current element with target.
3. Eliminate one complete row or column.
4. Continue until target is found or search space ends.
5. Each movement reduces the remaining search space.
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
