
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem: Spiral Matrix II
    LeetCode: 59

    Pattern:
    Boundary Shrinking + Simulation

    Core Idea:

    Create an n x n matrix and fill it with
    numbers from 1 to n*n in clockwise spiral order.

    Traversal Order:
    1. Left to Right
    2. Top to Bottom
    3. Right to Left
    4. Bottom to Top

    Four Boundaries:

    top    = First remaining row
    bottom = Last remaining row
    left   = First remaining column
    right  = Last remaining column

    Fast Recall:
    Create matrix -> Start value = 1
    -> Fill Top -> Right -> Bottom -> Left
    -> Shrink boundaries.

    Time Complexity: O(n²)
    Auxiliary Space: O(1), excluding output matrix.
*/

/*
    Function: generateMatrix()

    Algorithm:

    Step 1:
    Create an n x n matrix initialized with zeros.

    Step 2:
    Initialize four boundaries:

    top = 0
    bottom = n - 1
    left = 0
    right = n - 1

    Step 3:
    Initialize value = 1.

    Step 4: Fill Top Row
    Move left to right.
    Store value in matrix[top][j].
    Increment value after every insertion.
    Shrink top using top++.

    Step 5: Fill Right Column
    Move top to bottom.
    Store value in matrix[i][right].
    Increment value.
    Shrink right using right--.

    Step 6: Fill Bottom Row
    If top <= bottom:
    Move right to left.
    Store values in bottom row.
    Shrink bottom using bottom--.

    Step 7: Fill Left Column
    If left <= right:
    Move bottom to top.
    Store values in left column.
    Shrink left using left++.

    Step 8:
    Repeat until boundaries cross.

    Step 9:
    Return the filled matrix.

    Important:
    value++ means:
    First use the current value, then increment it.

    Pattern:
    Boundary Shrinking + Simulation.
*/
vector<vector<int>> generateMatrix(int n)
{
    if (n <= 0)
    {
        return {};
    }

    // Create an n x n matrix initialized with zeros.
    vector<vector<int>> matrix(n, vector<int>(n, 0));

    // Initialize four boundaries.
    int top = 0;
    int bottom = n - 1;
    int left = 0;
    int right = n - 1;

    // Starting number.
    int value = 1;

    // Continue until all boundaries are crossed.
    while (top <= bottom && left <= right)
    {
        // Step 1: Fill Top Row (Left to Right).
        for (int j = left; j <= right; j++)
        {
            matrix[top][j] = value++;
        }

        // Top row is filled.
        top++;

        // Step 2: Fill Right Column (Top to Bottom).
        for (int i = top; i <= bottom; i++)
        {
            matrix[i][right] = value++;
        }

        // Right column is filled.
        right--;

        // Step 3: Fill Bottom Row (Right to Left).
        if (top <= bottom)
        {
            for (int j = right; j >= left; j--)
            {
                matrix[bottom][j] = value++;
            }

            // Bottom row is filled.
            bottom--;
        }

        // Step 4: Fill Left Column (Bottom to Top).
        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                matrix[i][left] = value++;
            }

            // Left column is filled.
            left++;
        }
    }

    return matrix;
}

/*
    Example 1:

    Input:
    n = 3

    Output:

    1 2 3
    8 9 4
    7 6 5

    Explanation:

    Start with value = 1.

    Fill top row:
    1 2 3

    Fill right column:
    4 5

    Fill bottom row:
    6 7

    Fill left column:
    8

    Remaining center:
    9

    Example 2:

    Input:
    n = 1

    Output:
    1

    Explanation:
    Only one cell exists, so it receives 1.

    Time Complexity: O(n²)
    Every cell is filled exactly once.

    Auxiliary Space: O(1)
    Only boundary variables and value are used.

    Output Space: O(n²)
    The result matrix stores n*n elements.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Traverse every row.
    2. Print every element.
    3. Move to the next line.

    Time Complexity: O(n²)
    Auxiliary Space: O(1)
*/
void printMatrix(const vector<vector<int>> &matrix)
{
    for (const auto &row : matrix)
    {
        for (int value : row)
        {
            cout << value << " ";
        }

        cout << '\n';
    }
}

int main()
{
    int n;

    cout << "Enter n: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid matrix size.\n";
        return 0;
    }

    vector<vector<int>> answer = generateMatrix(n);

    cout << "\nSpiral Matrix:\n";
    printMatrix(answer);

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Generate a matrix in spiral order.
    - Fill numbers sequentially.
    - Move clockwise layer by layer.

    Think:
    Boundary Shrinking + Simulation.

    2. FOUR BOUNDARIES

    top = 0
    bottom = n - 1
    left = 0
    right = n - 1

    These boundaries represent the unfilled region.

    3. TRAVERSAL ORDER

    Top Row:
    matrix[top][j] = value++
    top++

    Right Column:
    matrix[i][right] = value++
    right--

    Bottom Row:
    matrix[bottom][j] = value++
    bottom--

    Left Column:
    matrix[i][left] = value++
    left++

    4. DRY RUN

    Input:
    n = 3

    Initial matrix:

    0 0 0
    0 0 0
    0 0 0

    Initial values:

    top = 0
    bottom = 2
    left = 0
    right = 2
    value = 1

    First traversal: Fill Top Row

    matrix[0][0] = 1
    matrix[0][1] = 2
    matrix[0][2] = 3

    Matrix:

    1 2 3
    0 0 0
    0 0 0

    top = 1

    Second traversal: Fill Right Column

    matrix[1][2] = 4
    matrix[2][2] = 5

    Matrix:

    1 2 3
    0 0 4
    0 0 5

    right = 1

    Third traversal: Fill Bottom Row

    matrix[2][1] = 6
    matrix[2][0] = 7

    Matrix:

    1 2 3
    0 0 4
    7 6 5

    bottom = 1

    Fourth traversal: Fill Left Column

    matrix[1][0] = 8

    Matrix:

    1 2 3
    8 0 4
    7 6 5

    left = 1

    Remaining boundaries:

    top = 1
    bottom = 1
    left = 1
    right = 1

    Remaining center cell:

    matrix[1][1] = 9

    Final Matrix:

    1 2 3
    8 9 4
    7 6 5

    5. WHY USE value++?

    Suppose:

    matrix[0][0] = value++;

    Initially value = 1.

    First:
    matrix[0][0] gets 1.
    Then value becomes 2.

    Next cell gets 2.
    Then value becomes 3.

    This ensures sequential filling.

    6. WHY CHECK BOUNDARIES?

    if (top <= bottom)

    Prevents filling an already processed row.

    if (left <= right)

    Prevents filling an already processed column.

    These checks are important for n = 1
    and for the final remaining layer.

    7. LC 54 VS LC 59

    LC 54:
    Existing matrix -> Read in spiral order.
    Output: vector<int>

    LC 59:
    Empty matrix -> Fill in spiral order.
    Output: vector<vector<int>>

    Common Pattern:
    Four boundaries + Boundary Shrinking.

    8. COMPLEXITY

    Time:
    O(n²)

    Every matrix cell is filled exactly once.

    Auxiliary Space:
    O(1)

    Output Space:
    O(n²)

    9. IMPORTANT EDGE CASES

    n = 1:
    1

    n = 2:

    1 2
    4 3

    n = 3:

    1 2 3
    8 9 4
    7 6 5

    10. COMMON MISTAKES

    1. Forgetting value++.
    2. Wrong traversal direction.
    3. Forgetting to shrink boundaries.
    4. Missing top <= bottom condition.
    5. Missing left <= right condition.
    6. Filling the center cell more than once.
    7. Confusing reading a spiral with generating a spiral.

    Final Recall:

    Start value = 1.
    Fill Top -> Right -> Bottom -> Left.
    Increment value after every insertion.
    Shrink the corresponding boundary.

    Core Pattern:
    Boundary Shrinking + Simulation.
*/
