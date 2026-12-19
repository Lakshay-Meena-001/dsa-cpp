
#include <iostream>
using namespace std;

int main()
{
    int matrix[3][3] = {
        {1, 3, 5},
        {7, 9, 11},
        {13, 15, 17}
    };

    int rows = 3;
    int cols = 3;

    for (int index = 0; index < rows * cols; index++)
    {
        int row = index / cols;
        int col = index % cols;

        cout << matrix[row][col] << " ";
    }

    return 0;
}

/*
Pattern Used:
Virtual Flattened Matrix Traversal.

Step-by-Step Algorithm:
1. Calculate total elements = rows * cols.
2. Run a loop from index 0 to total - 1.
3. Calculate row = index / cols.
4. Calculate col = index % cols.
5. Access matrix[row][col].
6. Print the element.

Dry Run:
index = 0 -> matrix[0][0] = 1
index = 1 -> matrix[0][1] = 3
index = 2 -> matrix[0][2] = 5
index = 3 -> matrix[1][0] = 7
index = 4 -> matrix[1][1] = 9
index = 5 -> matrix[1][2] = 11
index = 6 -> matrix[2][0] = 13
index = 7 -> matrix[2][1] = 15
index = 8 -> matrix[2][2] = 17

Output:
1 3 5 7 9 11 13 15 17

Time Complexity: O(rows * cols)
Space Complexity: O(1)
*/
