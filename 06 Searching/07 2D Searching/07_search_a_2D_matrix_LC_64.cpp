
/*
Question:
A m x n matrix is given with the following properties:

1. Integers in each row are sorted in ascending order.
2. The first integer of each row is greater than
   the last integer of the previous row.

Find whether the target exists in the matrix.

Input:
matrix = {
    {1, 3, 5, 7},
    {10, 11, 16, 20},
    {23, 30, 34, 60}
}
target = 16

Output:
true

Approach:
Binary Search on a virtually flattened matrix.

We treat the 2D matrix as a sorted 1D array
without actually creating a new array.

For a virtual 1D index:
row = index / cols
col = index % cols

Then apply normal Binary Search.
*/

#include <iostream>
#include <vector>
using namespace std;

bool searchMatrix(vector<vector<int>> &matrix, int target)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int low = 0;
    int high = rows * cols - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        int row = mid / cols;
        int col = mid % cols;

        if (matrix[row][col] == target)
        {
            return true;
        }
        else if (matrix[row][col] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return false;
}

int main()
{
    vector<vector<int>> matrix = {
        {1, 3, 5, 7},
        {10, 11, 16, 20},
        {23, 30, 34, 60}};

    int target = 16;

    cout << boolalpha << searchMatrix(matrix, target);

    return 0;
}

/*
Pattern Used:
Binary Search on a 2D Matrix.

Step-by-Step Algorithm:
1. Calculate total elements = rows * cols.
2. Initialize low = 0.
3. Initialize high = rows * cols - 1.
4. Calculate mid using:
   mid = low + (high - low) / 2
5. Convert virtual 1D index into 2D coordinates:
   row = mid / cols
   col = mid % cols
6. Compare matrix[row][col] with target.
7. If equal, return true.
8. If current element < target, search right half.
9. If current element > target, search left half.
10. If the search space becomes empty, return false.

Dry Run:
matrix = {
    {1, 3, 5, 7},
    {10, 11, 16, 20},
    {23, 30, 34, 60}
}

target = 16

Total elements = 3 * 4 = 12

Iteration 1:
low = 0, high = 11
mid = 0 + (11 - 0) / 2 = 5

row = 5 / 4 = 1
col = 5 % 4 = 1

matrix[1][1] = 11

11 < 16
Target right side mein hoga.
low = mid + 1 = 6

Iteration 2:
low = 6, high = 11
mid = 6 + (11 - 6) / 2 = 8

row = 8 / 4 = 2
col = 8 % 4 = 0

matrix[2][0] = 23

23 > 16
Target left side mein hoga.
high = mid - 1 = 7

Iteration 3:
low = 6, high = 7
mid = 6 + (7 - 6) / 2 = 6

row = 6 / 4 = 1
col = 6 % 4 = 2

matrix[1][2] = 16

16 == 16
Target found. Return true.

Time Complexity:
O(log(rows * cols))

Each iteration eliminates half of the search space.

Space Complexity:
O(1)

No additional array or data structure is created.

Important:
1. Matrix must satisfy both given sorting conditions.
2. We do not physically flatten the matrix.
3. cols must be non-zero.
4. For an empty matrix, handle it before accessing matrix[0].
5. Target absent hone par false return hoga.

Learning:
A 2D matrix can be searched using ordinary Binary
Search when its elements form one globally sorted
sequence in row-major order.

The key skill is converting a virtual 1D index
into its corresponding 2D coordinates.
*/
