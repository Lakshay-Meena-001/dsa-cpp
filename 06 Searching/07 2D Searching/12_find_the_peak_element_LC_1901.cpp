
/*
Question:
Given an m x n matrix, find any peak element.
A peak element is strictly greater than its four adjacent neighbours:
Top, Bottom, Left and Right.

Input:
{
    {10, 8, 10, 10},
    {14, 13, 12, 11},
    {15, 9, 11, 21},
    {16, 17, 19, 20}
}

Output:
{2, 3}

Approach:
Binary Search on Columns.

1. Find the middle column.
2. Find the maximum element in that column.
3. Compare it with left and right neighbours.
4. If it is greater than both, return its coordinates.
5. If right neighbour is greater, search right half.
6. Otherwise, search left half.
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// Finds the row index of the maximum element in a column.
int findMaxRow(vector<vector<int>> &matrix, int col)
{
    int rows = matrix.size();

    int maxRow = 0;

    for (int row = 1; row < rows; row++)
    {
        if (matrix[row][col] > matrix[maxRow][col])
        {
            maxRow = row;
        }
    }

    return maxRow;
}

// Finds the coordinates of any peak element.
vector<int> findPeakGrid(vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int low = 0;
    int high = cols - 1;

    while (low <= high)
    {
        int midCol = low + (high - low) / 2;

        // Find maximum element in the middle column.
        int maxRow = findMaxRow(matrix, midCol);

        int current = matrix[maxRow][midCol];

        // Handle boundary columns.
        int left = (midCol > 0) ? matrix[maxRow][midCol - 1] : INT_MIN;

        int right = (midCol < cols - 1) ? matrix[maxRow][midCol + 1] : INT_MIN;

        // Current element is greater than all four neighbours.
        if (current > left && current > right)
        {
            return {maxRow, midCol};
        }

        // A larger right neighbour exists.
        else if (right > current)
        {
            low = midCol + 1;
        }

        // A larger left neighbour exists.
        else
        {
            high = midCol - 1;
        }
    }

    return {-1, -1};
}

int main()
{
    vector<vector<int>> matrix =
        {
            {10, 8, 10, 10},
            {14, 13, 12, 11},
            {15, 9, 11, 21},
            {16, 17, 19, 20}};

    vector<int> answer = findPeakGrid(matrix);

    cout << "Peak Element Coordinates: ";
    cout << "[" << answer[0] << ", " << answer[1] << "]";

    return 0;
}

/*
Pattern Used:
Binary Search on Columns + Peak Finding.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = cols - 1.
2. Calculate middle column.
3. Find maximum element's row in that column.
4. Compare current element with left and right neighbours.
5. If current is greater than both, return its coordinates.
6. If right is greater, eliminate left half.
7. Otherwise, eliminate right half.
8. Repeat until a peak is found.

Dry Run:

Matrix:
10  8  10  10
14 13  12  11
15  9  11  21
16 17  19  20

Iteration 1:
low = 0, high = 3
midCol = 1

Maximum in column 1 = 17
Coordinates = (3, 1)

Left  = 16
Right = 19

19 > 17, so search right half.
low = 2

Iteration 2:
low = 2, high = 3
midCol = 2

Maximum in column 2 = 19
Coordinates = (3, 2)

Left  = 17
Right = 20

20 > 19, so search right half.
low = 3

Iteration 3:
low = 3, high = 3
midCol = 3

Maximum in column 3 = 21
Coordinates = (2, 3)

Left  = 11
Right = INT_MIN

21 > 11 and 21 > INT_MIN.

Peak found at (2, 3).

Time Complexity:
Finding maximum in one column = O(rows).
Binary Search on columns = O(log cols).

Total = O(rows * log cols).

Space Complexity:
O(1) auxiliary space.

Important:
- Matrix does not need to be sorted.
- Any valid peak can be returned.
- Missing boundary neighbours are treated as INT_MIN.
- Rows can also be used for Binary Search with O(cols * log rows).

Learning:
The maximum element of a selected column automatically
handles its vertical neighbours.
Only horizontal neighbours need to be checked.
A larger horizontal neighbour helps eliminate half
of the column search space.
*/
