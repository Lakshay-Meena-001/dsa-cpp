
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
27_Count_Negative_Numbers_In_A_Sorted_Matrix_LC_1351.cpp

Pattern:
Matrix Elimination

Approach:
Start from the bottom-left corner.
If the current element is negative,
count all elements to its right and move upward.
Otherwise, move right.

Core Idea:
Rows and columns are sorted in non-increasing order.
If one element is negative, all elements to its right
in that row must also be negative.

Time Complexity:
O(rows + cols)

Auxiliary Space:
O(1)

Learning:
1. Bottom-Left Traversal
2. Matrix Elimination
3. Count Multiple Elements Together
*/

int countNegatives(const vector<vector<int>> &grid)
{
    /*
    Step 1: Calculate matrix dimensions.

    Handle an empty matrix before accessing elements.
    */

    int rows = grid.size();

    if (rows == 0 || grid[0].empty())
    {
        return 0;
    }

    int cols = grid[0].size();

    /*
    Step 2: Start from the bottom-left corner.

    row = rows - 1
    col = 0

    This position helps us eliminate
    rows or count multiple elements together.
    */

    int row = rows - 1;
    int col = 0;

    int count = 0;

    /*
    Step 3: Apply Matrix Elimination.

    Continue while the current position
    remains inside the matrix.
    */

    while (row >= 0 && col < cols)
    {
        int current = grid[row][col];

        /*
        Current element is negative.

        Since the row is sorted in non-increasing order,
        every element to its right is also negative.

        Count all these elements together.
        Then move upward to the previous row.
        */

        if (current < 0)
        {
            count += cols - col;
            row--;
        }

        /*
        Current element is non-negative.

        Since the column is sorted in non-increasing order,
        every element above it is also non-negative.

        Move right to find negative elements.
        */

        else
        {
            col++;
        }
    }

    return count;
}

/*
Example:

Input:

4 4
4  3  2  -1
3  2  1  -1
1  1  -1 -2
-1 -1 -2 -3

Output:
8
*/

/*
Dry Run:

Grid:

4   3   2  -1
3   2   1  -1
1   1  -1  -2
-1 -1  -2  -3

Start:
row = 3
col = 0
count = 0

Iteration 1:

current = grid[3][0] = -1

Negative found.

Count remaining elements in this row:
count += 4 - 0
count = 4

Move upward:
row = 2

Iteration 2:

current = grid[2][0] = 1

Non-negative found.

Move right:
col = 1

Iteration 3:

current = grid[2][1] = 1

Non-negative found.

Move right:
col = 2

Iteration 4:

current = grid[2][2] = -1

Negative found.

Count remaining elements:
count += 4 - 2
count = 6

Move upward:
row = 1

Iteration 5:

current = grid[1][2] = 1

Non-negative found.

Move right:
col = 3

Iteration 6:

current = grid[1][3] = -1

Negative found.

Count remaining elements:
count += 4 - 3
count = 7

Move upward:
row = 0

Iteration 7:

current = grid[0][3] = -1

Negative found.

Count remaining elements:
count += 4 - 3
count = 8

Move upward:
row = -1

Loop ends.

Final Answer:
8
*/

/*
Pattern Recognition:

Use this approach when:

1. Every row is sorted in non-increasing order.
2. Every column is sorted in non-increasing order.
3. Multiple elements can be counted together.

Fast Recall:

Start at bottom-left:

current < 0:
Count cols - col.
Move UP.

current >= 0:
Move RIGHT.


Complexity Analysis:

Every movement either decreases row or increases col.

Maximum movements:
(rows - 1) upward movements.
(cols - 1) rightward movements.

Time Complexity:
O(rows + cols)

Auxiliary Space:
O(1)


Edge Cases:

1. All elements are negative.
2. No negative elements.
3. Only one row.
4. Only one column.
5. All elements are zero.
6. Mixed positive, zero and negative values.
7. Empty matrix.


Common Mistakes:

1. Counting only the current negative element.
2. Forgetting that all elements to its right are negative.
3. Moving down instead of upward after counting.
4. Treating zero as a negative number.
5. Using this approach when rows and columns
   are not sorted in non-increasing order.


Revision Notes:

1. Start from the bottom-left corner.
2. If negative, count all remaining elements to its right.
3. Move upward after counting.
4. If non-negative, move right.
5. Each movement eliminates unnecessary cells.
*/

int main()
{
    int rows, cols;

    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        cout << 0 << '\n';
        return 0;
    }

    vector<vector<int>> grid(rows, vector<int>(cols));

    /*
    Read matrix elements row by row.
    */

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> grid[i][j];
        }
    }

    cout << countNegatives(grid) << '\n';

    return 0;
}
