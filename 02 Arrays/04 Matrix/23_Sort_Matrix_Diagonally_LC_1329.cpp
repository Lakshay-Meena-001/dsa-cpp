
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

/*
    Problem: Sort the Matrix Diagonally
    LeetCode: 1329

    Pattern:
    Diagonal Grouping + Sorting

    Core Idea:

    Group elements belonging to the same diagonal.
    Sort each diagonal independently.
    Place sorted elements back into the matrix.

    Diagonal Key:

    key = row - column

    Same row - column means same top-left
    to bottom-right diagonal.

    Fast Recall:
    Group -> Sort -> Write Back.

    Time Complexity:
    O(rows * cols * log(min(rows, cols)))

    Auxiliary Space:
    O(rows * cols)
*/

/*
    Function: diagonalSort()

    Algorithm:

    Step 1:
    Get rows and columns.

    Step 2: Group Elements.

    Use an unordered_map:

    unordered_map<int, vector<int>> diagonals;

    For every cell (i, j):

    key = i - j

    Store:
    diagonals[key].push_back(matrix[i][j]);

    Step 3: Sort Diagonals.

    Traverse every group and sort its vector
    in ascending order.

    Step 4: Create an index map.

    index[key] stores the next unused element
    position for that diagonal.

    Step 5: Write Back.

    Traverse the matrix again.

    For every cell:
    key = i - j

    Assign:
    matrix[i][j] = diagonals[key][index[key]++];

    Step 6:
    Return the modified matrix.

    Important:
    We pass matrix by value because the original
    input is not required to be modified.

    Pattern:
    HashMap + Diagonal Grouping + Sorting.
*/
vector<vector<int>> diagonalSort(vector<vector<int>> matrix)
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

    // Step 1: Group elements by diagonal key.
    unordered_map<int, vector<int>> diagonals;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int key = i - j;

            diagonals[key].push_back(matrix[i][j]);
        }
    }

    // Step 2: Sort every diagonal independently.
    for (auto &entry : diagonals)
    {
        sort(entry.second.begin(), entry.second.end());
    }

    // Step 3: Track the next unused element in each diagonal.
    unordered_map<int, int> index;

    // Step 4: Place sorted elements back into the matrix.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int key = i - j;

            matrix[i][j] = diagonals[key][index[key]];
            index[key]++;
        }
    }

    return matrix;
}

/*
    Example 1:

    Input:
    3 4
    3 3 1 1
    2 2 1 2
    1 1 1 2

    Output:
    1 1 1 1
    1 2 2 2
    1 2 3 3

    Explanation:

    Diagonal key 0:
    [3, 2, 1] -> [1, 2, 3]

    Diagonal key -1:
    [3, 1, 2] -> [1, 2, 3]

    Diagonal key -2:
    [1, 2] -> [1, 2]

    Diagonal key -3:
    [1] -> [1]

    Diagonal key 1:
    [2, 1] -> [1, 2]

    Diagonal key 2:
    [1] -> [1]

    Each sorted group is written back to
    its original diagonal positions.

    Time Complexity:
    O(rows * cols * log(min(rows, cols)))

    Grouping: O(rows * cols)

    Sorting:
    Each diagonal of length L takes O(L log L).
    Maximum diagonal length is min(rows, cols).

    Writing back: O(rows * cols)

    Auxiliary Space: O(rows * cols)
    Diagonal vectors and index map store
    information for the matrix.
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

    vector<vector<int>> answer = diagonalSort(matrix);

    cout << "\nDiagonally Sorted Matrix:\n";

    for (const auto &row : answer)
    {
        for (int value : row)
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
    - Group elements by diagonal.
    - Sort each diagonal independently.
    - Preserve the diagonal positions.

    Think:
    Diagonal Grouping + Sorting.

    2. DIAGONAL IDENTIFICATION

    Formula:

    key = row - column

    Same row - column means same
    top-left to bottom-right diagonal.

    Example:

    1 2 3
    4 5 6
    7 8 9

    Main diagonal:

    (0,0): 0 - 0 = 0
    (1,1): 1 - 1 = 0
    (2,2): 2 - 2 = 0

    All belong to key 0.

    Upper-right diagonal:

    (0,1): 0 - 1 = -1
    (1,2): 1 - 2 = -1

    All belong to key -1.

    Lower-left diagonal:

    (1,0): 1 - 0 = 1
    (2,1): 2 - 1 = 1

    All belong to key 1.

    3. WHY row - column?

    For movement along a top-left to bottom-right
    diagonal:

    Row increases by 1.
    Column also increases by 1.

    Therefore:

    (i + 1) - (j + 1) = i - j

    The key remains unchanged.

    4. DRY RUN

    Matrix:

    3 3 1 1
    2 2 1 2
    1 1 1 2

    Grouping:

    key = 0:
    [3, 2, 1]

    key = -1:
    [3, 1, 2]

    key = -2:
    [1, 2]

    key = -3:
    [1]

    key = 1:
    [2, 1]

    key = 2:
    [1]

    Sorting:

    key = 0:
    [1, 2, 3]

    key = -1:
    [1, 2, 3]

    key = -2:
    [1, 2]

    key = -3:
    [1]

    key = 1:
    [1, 2]

    key = 2:
    [1]

    Writing Back:

    First cell (0,0):

    key = 0
    index[0] = 0

    matrix[0][0] = diagonals[0][0]
    = 1

    Next cell (0,1):

    key = -1
    index[-1] = 0

    matrix[0][1] = diagonals[-1][0]
    = 1

    Next cell (0,2):

    key = -2
    index[-2] = 0

    matrix[0][2] = diagonals[-2][0]
    = 1

    Each time a value is used, its index increases.

    Final Matrix:

    1 1 1 1
    1 2 2 2
    1 2 3 3

    5. WHY USE index MAP?

    After sorting, every diagonal has an ordered vector.

    But when writing back, we need to know
    which element to use next.

    index[key] tracks that position.

    Example:

    diagonals[0] = [1, 2, 3]

    First use:
    index[0] = 0 -> 1

    Second use:
    index[0] = 1 -> 2

    Third use:
    index[0] = 2 -> 3

    6. DIFFERENCE BETWEEN i+j AND i-j

    i + j:
    Groups top-right to bottom-left diagonals.

    i - j:
    Groups top-left to bottom-right diagonals.

    This problem sorts top-left to bottom-right
    diagonals, so we use i - j.

    7. COMPLEXITY

    Grouping:
    O(rows * cols)

    Sorting:
    O(rows * cols * log(min(rows, cols)))

    Writing Back:
    O(rows * cols)

    Total:
    O(rows * cols * log(min(rows, cols)))

    Auxiliary Space:
    O(rows * cols)

    8. IMPORTANT OBSERVATIONS

    1. Rectangular matrices are supported.
    2. Every diagonal is sorted independently.
    3. Sorting is in ascending order.
    4. Original diagonal positions remain unchanged.
    5. HashMap keys can be negative.
    6. index map tracks each diagonal's next element.
    7. Original matrix is preserved because it is passed
       by value.

    9. COMMON MISTAKES

    1. Using i + j instead of i - j.
    2. Sorting the entire matrix.
    3. Forgetting to sort every diagonal separately.
    4. Forgetting to reset or maintain the index per key.
    5. Writing sorted values to the wrong diagonal.
    6. Assuming diagonal keys cannot be negative.

    Final Recall:

    Group using i - j.
    Sort every group.
    Track position using index[key].
    Write values back.

    Core Pattern:
    HashMap + Diagonal Grouping + Sorting.
*/
