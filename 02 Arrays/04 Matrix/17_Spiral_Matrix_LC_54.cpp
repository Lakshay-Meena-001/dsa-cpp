
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem: Spiral Matrix
    LeetCode: 54

    Pattern:
    Boundary Shrinking + Simulation

    Core Idea:

    Traverse the matrix in clockwise spiral order.

    Four directions:
    1. Left to Right
    2. Top to Bottom
    3. Right to Left
    4. Bottom to Top

    Four Boundary Pointers:

    top    = First remaining row
    bottom = Last remaining row
    left   = First remaining column
    right  = Last remaining column

    Fast Recall:
    Top -> Right -> Bottom -> Left
    Shrink the corresponding boundary after traversal.

    Time Complexity: O(rows * cols)
    Auxiliary Space: O(1), excluding output.
    Output Space: O(rows * cols)
*/

/*
    Function: spiralOrder()

    Algorithm:

    Step 1:
    Get rows and columns.

    Step 2:
    Initialize four boundaries:

    top = 0
    bottom = rows - 1
    left = 0
    right = cols - 1

    Step 3:
    Continue while:

    top <= bottom && left <= right

    Step 4: Traverse Top Row
    Move left to right.
    Store matrix[top][j].
    Shrink top using top++.

    Step 5: Traverse Right Column
    Move top to bottom.
    Store matrix[i][right].
    Shrink right using right--.

    Step 6: Traverse Bottom Row
    Only if top <= bottom.
    Move right to left.
    Store matrix[bottom][j].
    Shrink bottom using bottom--.

    Step 7: Traverse Left Column
    Only if left <= right.
    Move bottom to top.
    Store matrix[i][left].
    Shrink left using left++.

    Step 8:
    Repeat until all boundaries are crossed.

    Step 9:
    Return the answer.

    Important:
    Boundary checks before bottom and left traversal
    prevent duplicate elements in single-row or
    single-column remaining layers.
*/
vector<int> spiralOrder(const vector<vector<int>> &matrix)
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

    vector<int> answer;

    // Initialize four boundaries.
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;

    // Continue until all boundaries are crossed.
    while (top <= bottom && left <= right)
    {
        // Step 1: Traverse Top Row (Left to Right).
        for (int j = left; j <= right; j++)
        {
            answer.push_back(matrix[top][j]);
        }

        // Top row is processed.
        top++;

        // Step 2: Traverse Right Column (Top to Bottom).
        for (int i = top; i <= bottom; i++)
        {
            answer.push_back(matrix[i][right]);
        }

        // Right column is processed.
        right--;

        // Step 3: Traverse Bottom Row (Right to Left).
        if (top <= bottom)
        {
            for (int j = right; j >= left; j--)
            {
                answer.push_back(matrix[bottom][j]);
            }

            // Bottom row is processed.
            bottom--;
        }

        // Step 4: Traverse Left Column (Bottom to Top).
        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                answer.push_back(matrix[i][left]);
            }

            // Left column is processed.
            left++;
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
    1 2 3 6 9 8 7 4 5

    Explanation:

    First layer:
    Top:    1 2 3
    Right:  6 9
    Bottom: 8 7
    Left:   4

    Remaining layer:
    5

    Final:
    1 2 3 6 9 8 7 4 5

    Example 2:

    Input:
    3 4
    1  2  3  4
    5  6  7  8
    9 10 11 12

    Output:
    1 2 3 4 8 12 11 10 9 5 6 7

    Time Complexity: O(rows * cols)
    Every matrix element is visited exactly once.

    Auxiliary Space: O(1)
    Only four boundary variables and loop variables
    are used.

    Output Space: O(rows * cols)
    The answer vector stores every matrix element.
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

    vector<int> answer = spiralOrder(matrix);

    cout << "\nSpiral Order:\n";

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
    - Traverse matrix in spiral order.
    - Move around outer boundary first.
    - Then process inner layers.

    Think:
    Four Boundaries + Boundary Shrinking.

    2. FOUR BOUNDARIES

    top = 0
    bottom = rows - 1
    left = 0
    right = cols - 1

    These variables represent the remaining
    unprocessed portion of the matrix.

    3. TRAVERSAL ORDER

    First:
    Left -> Right
    top++

    Second:
    Top -> Bottom
    right--

    Third:
    Right -> Left
    bottom--

    Fourth:
    Bottom -> Top
    left++

    Repeat.

    4. DRY RUN

    Matrix:

    1  2  3  4
    5  6  7  8
    9 10 11 12

    Initial boundaries:

    top = 0
    bottom = 2
    left = 0
    right = 3

    First traversal: Top Row

    1 2 3 4

    top = 1

    Second traversal: Right Column

    8 12

    right = 2

    Third traversal: Bottom Row

    11 10 9

    bottom = 1

    Fourth traversal: Left Column

    5

    left = 1

    Remaining boundaries:

    top = 1
    bottom = 1
    left = 1
    right = 2

    Second layer:

    Top Row:
    6 7

    top = 2

    Right Column:
    No element because top > bottom.

    Bottom Row:
    No element.

    Left Column:
    No element.

    Final Answer:

    1 2 3 4 8 12 11 10 9 5 6 7

    5. WHY CHECK top <= bottom?

    Before bottom-row traversal:

    if (top <= bottom)

    After traversing the top row, the remaining
    matrix might have no bottom row.

    Without this condition, an already processed
    row could be visited again.

    6. WHY CHECK left <= right?

    Before left-column traversal:

    if (left <= right)

    After traversing the right column, the
    remaining matrix might have no left column.

    This prevents duplicate elements.

    7. WHY USE FOUR BOUNDARIES?

    Instead of tracking visited cells, we shrink
    the unprocessed rectangle after every traversal.

    This makes the solution efficient and uses
    constant auxiliary space.

    8. COMPLEXITY

    Time:
    O(rows * cols)

    Every element is visited exactly once.

    Auxiliary Space:
    O(1)

    Output Space:
    O(rows * cols)

    9. IMPORTANT EDGE CASES

    1. Single element: 1 x 1 matrix.
    2. Single row: 1 x N matrix.
    3. Single column: N x 1 matrix.
    4. Rectangular matrix: M x N.
    5. Square matrix: N x N.

    10. COMMON MISTAKES

    1. Wrong traversal order.
    2. Forgetting to shrink a boundary.
    3. Missing top <= bottom check.
    4. Missing left <= right check.
    5. Traversing an already processed row or column.
    6. Incorrect loop direction for bottom and left.

    Final Recall:

    Top -> Right -> Bottom -> Left

    After every traversal, shrink its boundary.

    Core Pattern:
    Boundary Shrinking + Simulation.
*/
