
#include <iostream>
#include <vector>
using namespace std;

/*
    Topic   : Matrix Spiral Traversal
    File    : 07_Matrix_Spiral_Traversal.cpp

    Concepts:
    1. Clockwise Spiral Traversal
    2. Anti-Clockwise Spiral Traversal
    3. Boundary Shrinking
    4. Layer-by-Layer Traversal

    Pattern:
    Simulation + Four Boundary Pointers

    Core Idea:
    Matrix ko four boundaries mein divide karo:
    top, bottom, left, right.

    Har traversal ke baad jis boundary ko traverse
    kar liya hai, usse shrink kar do.

    Fast Recall:
    Clockwise     : Right -> Down -> Left -> Up
    Anti-Clockwise: Down -> Right -> Up -> Left

    Continue while:
    top <= bottom && left <= right
*/

/*
    Function: clockwiseSpiralTraversal()

    Algorithm:
    1. Top row ko left se right traverse karo.
       Uske baad top++.

    2. Right column ko top se bottom traverse karo.
       Uske baad right--.

    3. Agar rows remaining hain, bottom row ko
       right se left traverse karo.
       Uske baad bottom--.

    4. Agar columns remaining hain, left column ko
       bottom se top traverse karo.
       Uske baad left++.

    5. Jab tak boundaries valid hain, repeat karo.

    Pattern:
    Boundary Shrinking + Simulation

    Fast Recall:
    Clockwise = Right -> Down -> Left -> Up

    Important:
    Bottom row aur left column traverse karne se
    pehle boundary conditions check karna zaroori hai.
    Isse single row/column mein duplicate elements
    print nahi honge.
*/
void clockwiseSpiralTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;

    cout << "\nClockwise Spiral Traversal:\n";

    while (top <= bottom && left <= right)
    {
        /* Step 1: Traverse top row from left to right. */
        for (int j = left; j <= right; j++)
        {
            cout << matrix[top][j] << " ";
        }
        top++;

        /* Step 2: Traverse right column from top to bottom. */
        for (int i = top; i <= bottom; i++)
        {
            cout << matrix[i][right] << " ";
        }
        right--;

        /* Step 3: Traverse bottom row from right to left. */
        if (top <= bottom)
        {
            for (int j = right; j >= left; j--)
            {
                cout << matrix[bottom][j] << " ";
            }
            bottom--;
        }

        /* Step 4: Traverse left column from bottom to top. */
        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                cout << matrix[i][left] << " ";
            }
            left++;
        }
    }

    cout << '\n';
}

/*
    Example:
    Input Matrix:
    1  2  3  4
    5  6  7  8
    9 10 11 12

    Output:
    1 2 3 4 8 12 11 10 9 5 6 7

    Explanation:
    First layer:
    1 -> 2 -> 3 -> 4 -> 8 -> 12 -> 11 -> 10 -> 9 -> 5

    Inner layer:
    6 -> 7

    Time Complexity: O(rows * cols)
    Every element is visited exactly once.

    Auxiliary Space: O(1)
    Only four boundary variables and loop variables
    are used. No additional matrix or container.
*/

/*
    Function: antiClockwiseSpiralTraversal()

    Algorithm:
    1. Left column ko top se bottom traverse karo.
       Uske baad left++.

    2. Bottom row ko left se right traverse karo.
       Uske baad bottom--.

    3. Agar columns remaining hain, right column ko
       bottom se top traverse karo.
       Uske baad right--.

    4. Agar rows remaining hain, top row ko
       right se left traverse karo.
       Uske baad top++.

    5. Jab tak boundaries valid hain, repeat karo.

    Pattern:
    Boundary Shrinking + Simulation

    Fast Recall:
    Anti-Clockwise = Down -> Right -> Up -> Left

    Important:
    Right column aur top row traverse karne se
    pehle boundary conditions check karo.
    Ye duplicate traversal ko prevent karta hai.
*/
void antiClockwiseSpiralTraversal(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;

    cout << "\nAnti-Clockwise Spiral Traversal:\n";

    while (top <= bottom && left <= right)
    {
        /* Step 1: Traverse left column from top to bottom. */
        for (int i = top; i <= bottom; i++)
        {
            cout << matrix[i][left] << " ";
        }
        left++;

        /* Step 2: Traverse bottom row from left to right. */
        for (int j = left; j <= right; j++)
        {
            cout << matrix[bottom][j] << " ";
        }
        bottom--;

        /* Step 3: Traverse right column from bottom to top. */
        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
            {
                cout << matrix[i][right] << " ";
            }
            right--;
        }

        /* Step 4: Traverse top row from right to left. */
        if (top <= bottom)
        {
            for (int j = right; j >= left; j--)
            {
                cout << matrix[top][j] << " ";
            }
            top++;
        }
    }

    cout << '\n';
}

/*
    Example:
    Input Matrix:
    1  2  3  4
    5  6  7  8
    9 10 11 12

    Output:
    1 5 9 10 11 12 8 4 3 2 6 7

    Explanation:
    First layer:
    1 -> 5 -> 9 -> 10 -> 11 -> 12 -> 8 -> 4 -> 3 -> 2

    Inner layer:
    6 -> 7

    Time Complexity: O(rows * cols)
    Every element is visited exactly once.

    Auxiliary Space: O(1)
    Only boundary variables and loop variables are used.
*/

int main()
{
    int rows, cols;

    cout << "Enter rows and columns: ";
    cin >> rows >> cols;

    /* Validate dimensions before creating the matrix. */
    if (rows <= 0 || cols <= 0)
    {
        cout << "Invalid matrix dimensions.\n";
        return 0;
    }

    vector<vector<int>> matrix(rows, vector<int>(cols));

    cout << "Enter matrix elements:\n";

    /* Read matrix elements row by row. */
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    clockwiseSpiralTraversal(matrix);
    antiClockwiseSpiralTraversal(matrix);

    return 0;
}

/*
    ==========================================================
                    COMPLETE REVISION NOTES
    ==========================================================

    1. PATTERN RECOGNITION

    Question asks:
    - Print matrix in spiral order.
    - Traverse matrix layer by layer.
    - Move around matrix boundaries.
    - Print elements in clockwise/anti-clockwise order.

    Think:
    Simulation + Boundary Shrinking.

    Four boundaries:
    top    = First remaining row
    bottom = Last remaining row
    left   = First remaining column
    right  = Last remaining column

    Continue:
    while (top <= bottom && left <= right)


    2. CLOCKWISE TRAVERSAL

    Direction:
    Right -> Down -> Left -> Up

    Operations:
    1. Top row:       left to right
                       top++

    2. Right column:  top to bottom
                       right--

    3. Bottom row:    right to left
                       bottom--

    4. Left column:   bottom to top
                       left++


    3. ANTI-CLOCKWISE TRAVERSAL

    Direction:
    Down -> Right -> Up -> Left

    Operations:
    1. Left column:   top to bottom
                       left++

    2. Bottom row:    left to right
                       bottom--

    3. Right column:  bottom to top
                       right--

    4. Top row:       right to left
                       top++


    4. DRY RUN: CLOCKWISE

    Matrix:
    1  2  3  4
    5  6  7  8
    9 10 11 12

    Initial boundaries:
    top = 0, bottom = 2
    left = 0, right = 3

    First layer:

    Step 1: Top row
    1 2 3 4
    top = 1

    Step 2: Right column
    8 12
    right = 2

    Step 3: Bottom row
    11 10 9
    bottom = 1

    Step 4: Left column
    5
    left = 1

    Remaining boundaries:
    top = 1, bottom = 1
    left = 1, right = 2

    Second layer:

    Step 1: Top row
    6 7
    top = 2

    Now:
    top > bottom

    Stop.

    Final output:
    1 2 3 4 8 12 11 10 9 5 6 7


    5. WHY ARE CONDITION CHECKS IMPORTANT?

    Consider a matrix with one row:

    1 2 3 4

    After traversing the top row:
    top becomes 1.

    bottom is still 0.

    Therefore:
    top <= bottom is false.

    Bottom row must not be traversed again.

    Similarly, for one remaining column, right and left
    boundaries can overlap.

    These checks prevent duplicate elements.


    6. EDGE CASES

    Case 1: Single element
    5

    Clockwise:      5
    Anti-clockwise: 5

    Case 2: Single row
    1 2 3 4

    Clockwise:      1 2 3 4
    Anti-clockwise: 1 2 3 4

    Case 3: Single column
    1
    2
    3
    4

    Clockwise:      1 2 3 4
    Anti-clockwise: 1 2 3 4

    Case 4: Rectangular matrix
    Both traversals must work for rows != cols.

    Case 5: Square matrix
    Both traversals work normally.


    7. TIME AND SPACE COMPLEXITY

    Let:
    rows = Number of rows
    cols = Number of columns

    Clockwise:
    Time = O(rows * cols)
    Space = O(1)

    Anti-Clockwise:
    Time = O(rows * cols)
    Space = O(1)

    Why?

    Every matrix element is printed exactly once
    in each traversal.

    The four boundaries shrink after each side is
    processed. No element is revisited.

    We do not create another matrix or store the
    traversal in an additional container.

    Note:
    If we returned the traversal in a vector instead
    of printing it, output storage would require
    O(rows * cols) space.


    8. COMMON MISTAKES

    1. Forgetting to shrink a boundary.
    2. Updating the wrong boundary.
    3. Missing top <= bottom condition.
    4. Missing left <= right condition.
    5. Assuming matrix must be square.
    6. Accessing matrix[0] without validating dimensions.
    7. Confusing clockwise and anti-clockwise directions.

    Final Recall:

    Clockwise:
    Top -> Right -> Bottom -> Left

    Anti-Clockwise:
    Left -> Bottom -> Right -> Top

    Both use:
    Four boundaries + Simulation + Boundary Shrinking.

    ==========================================================
*/

/*
    COMPLETE PROGRAM SAMPLE

    Input:
    3 4
    1 2 3 4
    5 6 7 8
    9 10 11 12

    Output:
    Clockwise Spiral Traversal:
    1 2 3 4 8 12 11 10 9 5 6 7

    Anti-Clockwise Spiral Traversal:
    1 5 9 10 11 12 8 4 3 2 6 7
*/
