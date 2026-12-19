
#include <iostream>
using namespace std;

int main()
{
    int rows = 3;
    int cols = 3;

    int index = 7;

    int row = index / cols;
    int col = index % cols;

    cout << "Row: " << row << endl;
    cout << "Column: " << col << endl;

    return 0;
}

/*
Pattern Used:
1D Index to 2D Coordinate Mapping.

Step-by-Step Algorithm:
1. Take the number of columns.
2. Take the given 1D index.
3. Calculate row = index / cols.
4. Calculate col = index % cols.
5. The resulting row and column represent the matrix position.

Dry Run:
index = 7
cols = 3

row = 7 / 3 = 2
col = 7 % 3 = 1

Position = matrix[2][1]

Time Complexity: O(1)
Space Complexity: O(1)
*/
