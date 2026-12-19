
#include <iostream>
using namespace std;

int main()
{
    int matrix[3][3] = {
        {1, 3, 5},
        {7, 9, 11},
        {13, 15, 17}};

    int rows = 3;
    int cols = 3;

    int target = 11;

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            if (matrix[row][col] == target)
            {
                cout << "Found at: " << row << ", " << col;

                return 0;
            }
        }
    }

    cout << "Not Found";

    return 0;
}

/*
Pattern Used:
Linear Search in a 2D Matrix.

Step-by-Step Algorithm:
1. Start traversing from the first row.
2. Visit every column in the current row.
3. Compare the current element with target.
4. If equal, print row and column and stop.
5. If all elements are checked, print Not Found.

Dry Run:
target = 11

matrix[0][0] = 1  -> Not Found
matrix[0][1] = 3  -> Not Found
matrix[0][2] = 5  -> Not Found

matrix[1][0] = 7  -> Not Found
matrix[1][1] = 9  -> Not Found
matrix[1][2] = 11 -> Found!

Answer: (1, 2)

Time Complexity:
O(rows * cols)

Space Complexity:
O(1)
*/
