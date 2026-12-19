
#include <iostream>
using namespace std;

int main()
{
    int matrix[3][3] = {
        {1, 3, 5},
        {7, 9, 11},
        {13, 15, 17}
    };

    int row = 1;
    int col = 2;

    int element = matrix[row][col];

    cout << "Element: " << element;

    return 0;
}

/*
Pattern Used:
2D Matrix Indexing.

Step-by-Step Algorithm:
1. Create a 2D matrix.
2. Initialize the required row and column.
3. Access matrix[row][col].
4. Print the element.

Dry Run:
row = 1
col = 2

matrix[1][2] = 11

Output: Element: 11

Time Complexity: O(1)
Space Complexity: O(1)
*/
