
#include <iostream>
#include <vector>
using namespace std;

pair<int, int> staircaseSearch(
    vector<vector<int>> &matrix,
    int target)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    // Start from top-right corner.
    int row = 0;
    int col = cols - 1;

    while (row < rows && col >= 0)
    {
        int current = matrix[row][col];

        if (current == target)
        {
            return {row, col};
        }
        else if (current > target)
        {
            // Current column cannot contain target.
            col--;
        }
        else
        {
            // Current row cannot contain target.
            row++;
        }
    }

    return {-1, -1};
}

int main()
{
    vector<vector<int>> matrix = {
        {1, 4, 7, 11},
        {2, 5, 8, 12},
        {3, 6, 9, 16}};

    int target = 8;

    pair<int, int> result =
        staircaseSearch(matrix, target);

    if (result.first != -1)
    {
        cout << "Target found at: ("
             << result.first << ", "
             << result.second << ")";
    }
    else
    {
        cout << "Target not found";
    }

    return 0;
}

/*
PATTERN:
Staircase Search (2D Matrix)

ALGORITHM:
1. Start from top-right corner.
2. If current == target, return its coordinates.
3. If current > target, move left.
4. If current < target, move down.
5. If boundaries are crossed, target is absent.

DRY RUN:
Matrix:
1  4  7  11
2  5  8  12
3  6  9  16

Target = 8

(0,3) -> 11 > 8 -> Move left
(0,2) ->  7 < 8 -> Move down
(1,2) ->  8 == 8 -> Found

Output: (1, 2)

TIME COMPLEXITY:
O(rows + cols)
At most rows + cols - 1 movements.

SPACE COMPLEXITY:
O(1)
Only row and col variables are used.
*/
