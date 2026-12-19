
/*
Question:
Given an m x n matrix where:

1. Each row is sorted in ascending order.
2. Each column is sorted in ascending order.

Find whether the target exists in the matrix.

Input:
matrix = {
    {1, 4, 7, 11},
    {2, 5, 8, 12},
    {3, 6, 9, 16},
    {10, 13, 14, 17}
}
target = 5

Output:
true

Approach:
Staircase Search.

Start from the top-right corner.

If current element > target:
    Move left.

If current element < target:
    Move down.

If current element == target:
    Return true.

Each movement eliminates one complete row or column.
*/

#include <iostream>
#include <vector>
using namespace std;

bool searchMatrix(vector<vector<int>> &matrix, int target)
{
    if (matrix.empty() || matrix[0].empty())
    {
        return false;
    }

    int rows = matrix.size();
    int cols = matrix[0].size();

    int row = 0;
    int col = cols - 1;

    while (row < rows && col >= 0)
    {
        int current = matrix[row][col];

        if (current == target)
        {
            return true;
        }
        else if (current > target)
        {
            col--;
        }
        else
        {
            row++;
        }
    }

    return false;
}

int main()
{
    vector<vector<int>> matrix = {
        {1, 4, 7, 11},
        {2, 5, 8, 12},
        {3, 6, 9, 16},
        {10, 13, 14, 17}};

    int target = 5;

    cout << boolalpha << searchMatrix(matrix, target);

    return 0;
}

/*
Pattern Used:
Staircase Search in a Row-wise and Column-wise
Sorted Matrix.

Step-by-Step Algorithm:
1. Handle an empty matrix.
2. Calculate rows and columns.
3. Start from the top-right corner.
4. Compare current element with target.
5. If equal, return true.
6. If current > target, move left.
7. If current < target, move down.
8. Continue while row < rows and col >= 0.
9. If boundaries are crossed, return false.

Dry Run:
matrix = {
    {1, 4, 7, 11},
    {2, 5, 8, 12},
    {3, 6, 9, 16},
    {10, 13, 14, 17}
}

target = 5

Start:
row = 0, col = 3
matrix[0][3] = 11

11 > 5
Move left.
col = 2

matrix[0][2] = 7

7 > 5
Move left.
col = 1

matrix[0][1] = 4

4 < 5
Move down.
row = 1

matrix[1][1] = 5

5 == 5
Return true.

Time Complexity:
O(rows + cols)

At most rows - 1 downward moves and
cols - 1 leftward moves.

Space Complexity:
O(1)

Important:
1. Both rows and columns must be sorted ascending.
2. The entire matrix need not be globally sorted.
3. Do not use virtual flattening Binary Search here.
4. Empty matrix returns false.
5. Target absent hone par boundaries cross ho jayengi.

Learning:
When rows and columns are independently sorted,
start from a corner where one comparison can
eliminate an entire row or column.

This is the core idea of Staircase Search.
*/
