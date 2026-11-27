
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
    Problem: Diagonal Traverse
    LeetCode: 498

    Pattern:
    Diagonal Grouping + Alternating Reversal

    Core Idea:

    Every diagonal has the same value of:

    diagonalNumber = row + column

    Group all elements having the same row + column.

    Then:
    Even diagonal  -> Reverse its elements.
    Odd diagonal   -> Keep its original order.

    Fast Recall:
    Diagonal = i + j
    Even  -> Reverse
    Odd   -> Normal

    Time Complexity: O(rows * cols)
    Auxiliary Space: O(rows * cols)
    Output Space: O(rows * cols)
*/

/*
    Function: findDiagonalOrder()

    Algorithm:

    Step 1:
    Get rows and columns.

    Step 2:
    Calculate the total number of diagonals:

    rows + cols - 1

    Step 3:
    Create a vector of vectors to store
    elements belonging to each diagonal.

    Step 4:
    Traverse the original matrix.

    For every cell (i, j):

    diagonalNumber = i + j

    Store:
    diagonals[i + j].push_back(matrix[i][j]);

    Step 5:
    Traverse all diagonal groups.

    Step 6:
    If diagonal index is even:
    Reverse that diagonal.

    If diagonal index is odd:
    Keep its original order.

    Step 7:
    Append all diagonal elements to answer.

    Step 8:
    Return answer.

    Pattern:
    Grouping + Alternating Reversal.

    Important:
    The original matrix is not modified.
    We only rearrange elements inside diagonal groups.
*/
vector<int> findDiagonalOrder(const vector<vector<int>> &matrix)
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

    // Total number of diagonals.
    int totalDiagonals = rows + cols - 1;

    // Store elements belonging to each diagonal.
    vector<vector<int>> diagonals(totalDiagonals);

    // Step 1: Group elements by row + column.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int diagonalNumber = i + j;

            diagonals[diagonalNumber].push_back(matrix[i][j]);
        }
    }

    vector<int> answer;
    answer.reserve(rows * cols);

    // Step 2: Build the final diagonal traversal.
    for (int d = 0; d < totalDiagonals; d++)
    {
        // Reverse every even-indexed diagonal.
        if (d % 2 == 0)
        {
            reverse(diagonals[d].begin(), diagonals[d].end());
        }

        // Append the current diagonal to the answer.
        for (int value : diagonals[d])
        {
            answer.push_back(value);
        }
    }

    return answer;
}

/*
    Example 1:

    Input:
    3 3
    1 2 3
    4 5 6
    7 8 9

    Output:
    1 2 4 7 5 3 6 8 9

    Explanation:

    Diagonal 0:
    [1]
    Even -> Reverse
    Result: [1]

    Diagonal 1:
    [2, 4]
    Odd -> Normal
    Result: [2, 4]

    Diagonal 2:
    [3, 5, 7]
    Even -> Reverse
    Result: [7, 5, 3]

    Diagonal 3:
    [6, 8]
    Odd -> Normal
    Result: [6, 8]

    Diagonal 4:
    [9]
    Even -> Reverse
    Result: [9]

    Final:
    1 2 4 7 5 3 6 8 9

    Example 2:

    Input:
    2 3
    1 2 3
    4 5 6

    Output:
    1 2 4 5 3 6

    Explanation:

    Diagonal 0: [1]
    Diagonal 1: [2, 4]
    Diagonal 2: [3, 5]
    Diagonal 3: [6]

    Final:
    1 2 4 5 3 6

    Time Complexity: O(rows * cols)
    Grouping visits every cell once.
    Reversing all groups takes O(rows * cols) total.
    Building the answer also takes O(rows * cols).

    Auxiliary Space: O(rows * cols)
    All matrix elements are stored in diagonal groups.

    Output Space: O(rows * cols)
    The answer vector stores all matrix elements.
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

    vector<int> answer = findDiagonalOrder(matrix);

    cout << "\nDiagonal Traversal:\n";

    for (int value : answer)
    {
        cout << value << " ";
    }

    cout << '\n';

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Traverse matrix diagonally.
    - Group cells belonging to the same diagonal.
    - Change traversal direction alternately.

    Think:
    Row + Column Grouping.

    2. HOW TO IDENTIFY A DIAGONAL?

    Formula:

    diagonalNumber = row + column

    Cells having the same row + column
    belong to the same top-left to bottom-right diagonal.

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

    3 x 3 matrix:
    3 + 3 - 1 = 5 diagonals.

    2 x 3 matrix:
    2 + 3 - 1 = 4 diagonals.

    4. DRY RUN

    Matrix:

    1 2 3
    4 5 6
    7 8 9

    Initially:

    diagonals = [[], [], [], [], []]

    Grouping:

    matrix[0][0] = 1
    diagonalNumber = 0 + 0 = 0

    diagonals[0] = [1]

    matrix[0][1] = 2
    diagonalNumber = 0 + 1 = 1

    diagonals[1] = [2]

    matrix[0][2] = 3
    diagonalNumber = 0 + 2 = 2

    diagonals[2] = [3]

    matrix[1][0] = 4
    diagonalNumber = 1 + 0 = 1

    diagonals[1] = [2, 4]

    matrix[1][1] = 5
    diagonalNumber = 1 + 1 = 2

    diagonals[2] = [3, 5]

    matrix[1][2] = 6
    diagonalNumber = 1 + 2 = 3

    diagonals[3] = [6]

    matrix[2][0] = 7
    diagonalNumber = 2 + 0 = 2

    diagonals[2] = [3, 5, 7]

    matrix[2][1] = 8
    diagonalNumber = 2 + 1 = 3

    diagonals[3] = [6, 8]

    matrix[2][2] = 9
    diagonalNumber = 2 + 2 = 4

    diagonals[4] = [9]

    Final groups:

    d = 0 -> [1]
    d = 1 -> [2, 4]
    d = 2 -> [3, 5, 7]
    d = 3 -> [6, 8]
    d = 4 -> [9]

    5. ALTERNATING REVERSAL

    d = 0:
    Even -> Reverse [1]
    Result: [1]

    d = 1:
    Odd -> Normal [2, 4]
    Result: [2, 4]

    d = 2:
    Even -> Reverse [3, 5, 7]
    Result: [7, 5, 3]

    d = 3:
    Odd -> Normal [6, 8]
    Result: [6, 8]

    d = 4:
    Even -> Reverse [9]
    Result: [9]

    Final Answer:

    1 2 4 7 5 3 6 8 9

    6. WHY USE reverse()?

    reverse(begin, end) reverses the elements
    inside the given range.

    Example:

    [3, 5, 7]

    After reverse():

    [7, 5, 3]

    It modifies the diagonal group itself,
    not the original matrix.

    7. COMPLEXITY

    Grouping:
    O(rows * cols)

    Reversing all diagonal groups:
    O(rows * cols)

    Building answer:
    O(rows * cols)

    Total Time:
    O(rows * cols)

    Auxiliary Space:
    O(rows * cols)

    Output Space:
    O(rows * cols)

    8. IMPORTANT OBSERVATIONS

    1. Diagonal number is i + j.
    2. Total diagonals are rows + cols - 1.
    3. Even diagonals are reversed.
    4. Odd diagonals remain unchanged.
    5. Rectangular matrices are supported.
    6. Original matrix remains unchanged.
    7. Every element belongs to exactly one diagonal.

    9. COMMON MISTAKES

    1. Using i - j instead of i + j.
    2. Calculating the wrong number of diagonals.
    3. Reversing odd diagonals instead of even diagonals.
    4. Forgetting to append grouped elements to answer.
    5. Confusing diagonal grouping order with final traversal order.

    Final Recall:

    Group using i + j.
    Even diagonal -> Reverse.
    Odd diagonal -> Normal.
    Append all groups.

    Core Pattern:
    Diagonal Grouping + Alternating Reversal.
*/
