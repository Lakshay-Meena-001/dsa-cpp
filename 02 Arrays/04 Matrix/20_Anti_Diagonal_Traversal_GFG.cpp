
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem: Anti-Diagonal Traversal
    Platform: GFG

    Pattern:
    Diagonal Grouping

    Core Idea:

    Elements having the same row + column
    belong to the same anti-diagonal.

    Formula:

    diagonalNumber = i + j

    Group elements using:
    diagonals[i + j].push_back(matrix[i][j]);

    Unlike LC 498:
    No alternating reversal is required.

    Fast Recall:
    Same i + j -> Same anti-diagonal.
    Store elements in traversal order.

    Time Complexity: O(rows * cols)
    Output Space: O(rows * cols)
*/

/*
    Function: antiDiagonalTraversal()

    Algorithm:

    Step 1:
    Get the number of rows and columns.

    Step 2:
    Calculate total anti-diagonals:

    rows + cols - 1

    Step 3:
    Create a vector of vectors to store
    elements belonging to each diagonal.

    Step 4:
    Traverse the original matrix row-wise.

    Step 5:
    For every cell (i, j), calculate:

    diagonalNumber = i + j

    Step 6:
    Insert the current element into its group:

    diagonals[i + j].push_back(matrix[i][j]);

    Step 7:
    Return all diagonal groups.

    Pattern:
    Diagonal Grouping.

    Important:
    We do not reverse any diagonal.
    Row-wise traversal naturally preserves
    the required order within each group.
*/
vector<vector<int>> antiDiagonalTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();

    if (rows == 0)
    {
        return {};
    }

    int cols = matrix[0].size();

    if (cols == 0)
    {
        return {};
    }

    // Calculate total number of anti-diagonals.
    int totalDiagonals = rows + cols - 1;

    // Store elements belonging to each anti-diagonal.
    vector<vector<int>> diagonals(totalDiagonals);

    // Group elements using row + column.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int diagonalNumber = i + j;

            diagonals[diagonalNumber].push_back(matrix[i][j]);
        }
    }

    return diagonals;
}

/*
    Example 1:

    Input:
    3 3
    1 2 3
    4 5 6
    7 8 9

    Output:

    1
    2 4
    3 5 7
    6 8
    9

    Explanation:

    Diagonal 0:
    [1]

    Diagonal 1:
    [2, 4]

    Diagonal 2:
    [3, 5, 7]

    Diagonal 3:
    [6, 8]

    Diagonal 4:
    [9]

    No reversal is performed.

    Example 2:

    Input:
    2 3
    1 2 3
    4 5 6

    Output:

    1
    2 4
    3 5
    6

    Time Complexity: O(rows * cols)
    Every matrix element is visited exactly once.

    Output Space: O(rows * cols)
    All elements are stored in diagonal groups.
*/

int main()
{
    int rows, cols;

    cout << "Enter rows and columns: ";
    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    vector<vector<int>> matrix(rows, vector<int>(cols));

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    vector<vector<int>> answer = antiDiagonalTraversal(matrix);

    cout << "\nAnti-Diagonal Traversal:\n";

    for (const auto &diagonal : answer)
    {
        for (int value : diagonal)
        {
            cout << value << " ";
        }

        cout << '\n';
    }

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Group matrix elements diagonally.
    - Return elements belonging to the same diagonal.
    - Traverse anti-diagonals separately.

    Think:
    Diagonal Grouping using i + j.

    2. DIAGONAL IDENTIFICATION

    Formula:

    diagonalNumber = row + column

    Same row + column means same anti-diagonal.

    Example:

    1 2 3
    4 5 6
    7 8 9

    Diagonal 0:
    (0,0) -> 1

    Diagonal 1:
    (0,1) -> 2
    (1,0) -> 4

    Diagonal 2:
    (0,2) -> 3
    (1,1) -> 5
    (2,0) -> 7

    Diagonal 3:
    (1,2) -> 6
    (2,1) -> 8

    Diagonal 4:
    (2,2) -> 9

    3. WHY rows + cols - 1?

    For an R x C matrix:

    Total diagonals = R + C - 1

    Example:

    3 x 3:
    3 + 3 - 1 = 5 diagonals.

    2 x 3:
    2 + 3 - 1 = 4 diagonals.

    4. DRY RUN

    Matrix:

    1 2 3
    4 5 6
    7 8 9

    Initially:

    diagonals = [[], [], [], [], []]

    First row:

    matrix[0][0] = 1
    diagonalNumber = 0 + 0 = 0

    diagonals[0] = [1]

    matrix[0][1] = 2
    diagonalNumber = 0 + 1 = 1

    diagonals[1] = [2]

    matrix[0][2] = 3
    diagonalNumber = 0 + 2 = 2

    diagonals[2] = [3]

    Second row:

    matrix[1][0] = 4
    diagonalNumber = 1 + 0 = 1

    diagonals[1] = [2, 4]

    matrix[1][1] = 5
    diagonalNumber = 1 + 1 = 2

    diagonals[2] = [3, 5]

    matrix[1][2] = 6
    diagonalNumber = 1 + 2 = 3

    diagonals[3] = [6]

    Third row:

    matrix[2][0] = 7
    diagonalNumber = 2 + 0 = 2

    diagonals[2] = [3, 5, 7]

    matrix[2][1] = 8
    diagonalNumber = 2 + 1 = 3

    diagonals[3] = [6, 8]

    matrix[2][2] = 9
    diagonalNumber = 2 + 2 = 4

    diagonals[4] = [9]

    Final Groups:

    [1]
    [2, 4]
    [3, 5, 7]
    [6, 8]
    [9]

    5. WHY NO REVERSE?

    Row-wise traversal visits cells in increasing
    row order.

    For a fixed diagonal:

    [3, 5, 7]

    Coordinates:

    3 -> (0, 2)
    5 -> (1, 1)
    7 -> (2, 0)

    This is already the required anti-diagonal order.

    Therefore, no reverse() operation is required.

    6. GFG VS LC 498

    GFG:
    Group using i + j.
    Preserve each group's order.
    Return diagonal groups.

    LC 498:
    Group using i + j.
    Reverse even-indexed groups.
    Combine all groups into one vector.

    Common Concept:
    Diagonal Grouping.

    7. COMPLEXITY

    Grouping:
    O(rows * cols)

    Every matrix element is visited once.

    Output Space:
    O(rows * cols)

    All matrix elements are stored in the
    returned diagonal groups.

    8. IMPORTANT OBSERVATIONS

    1. Rectangular matrices are supported.
    2. Total diagonals = rows + cols - 1.
    3. Same i + j means same diagonal.
    4. Every element belongs to exactly one group.
    5. No reversal is required.
    6. Original matrix remains unchanged.

    9. COMMON MISTAKES

    1. Using i - j instead of i + j.
    2. Calculating incorrect diagonal count.
    3. Reversing diagonals unnecessarily.
    4. Confusing this problem with LC 498.
    5. Forgetting to preserve element order.

    Final Recall:

    Calculate i + j.
    Group elements by that index.
    Return groups without reversing.

    Core Pattern:
    Diagonal Grouping.
*/
