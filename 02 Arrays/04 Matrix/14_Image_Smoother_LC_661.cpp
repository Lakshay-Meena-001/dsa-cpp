
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem : Image Smoother
    LeetCode : 661

    Pattern:
    8-Direction Matrix Traversal

    Concepts:
    1. 8-Direction Traversal
    2. Direction Arrays
    3. Boundary Checking
    4. Neighbourhood Processing
    5. Integer Division

    Core Idea:

    For every cell:
    1. Visit itself and all 8 neighbouring positions.
    2. Ignore positions outside the matrix.
    3. Calculate sum of valid neighbours.
    4. Calculate count of valid neighbours.
    5. Store integer average in result matrix.

    3 x 3 Neighbourhood:

    Top-Left    Top      Top-Right
    Left        Current  Right
    Bottom-Left Bottom   Bottom-Right

    Direction Arrays:

    dr = {-1,-1,-1, 0,0,0, 1,1,1}
    dc = {-1, 0, 1,-1,0,1,-1,0,1}

    Coordinate Mapping:
    newRow = i + dr[k]
    newCol = j + dc[k]

    Fast Recall:
    Direction Arrays + Valid Boundary Check.

    Time:
    O(rows * cols)

    Auxiliary Space:
    O(rows * cols) for result matrix.
*/

/*
    Function: imageSmoother()

    Algorithm:

    Step 1:
    Get number of rows and columns.

    Step 2:
    Create result matrix of the same dimensions.

    Step 3:
    Define 8 direction combinations, including
    the current cell (0, 0).

    Step 4:
    Traverse every cell using two nested loops.

    Step 5:
    Initialize sum = 0 and count = 0.

    Step 6:
    Visit all 9 possible neighbourhood positions.

    Step 7:
    Calculate neighbour coordinates using direction arrays.

    Step 8:
    Check whether coordinates are inside the matrix.

    Valid condition:
    newRow >= 0 && newRow < rows
    newCol >= 0 && newCol < cols

    Step 9:
    Add valid neighbour value to sum.
    Increment count.

    Step 10:
    Calculate integer average:
    answer[i][j] = sum / count

    Step 11:
    Return result matrix.

    Pattern:
    Nested Loop + Direction Arrays + Boundary Validation.

    Important:
    Current cell is also included in the average.
    Integer division automatically discards the fractional
    part for non-negative image values.
*/
vector<vector<int>> imageSmoother( const vector<vector<int>> &img)
{
    int rows = img.size();

    if (rows == 0)
    {
        return {};
    }

    int cols = img[0].size();

    if (cols == 0)
    {
        return {};
    }

    vector<vector<int>> answer(rows, vector<int>(cols));

    int dr[] = {-1, -1, -1, 0, 0, 0, 1, 1, 1};
    int dc[] = {-1, 0, 1, -1, 0, 1, -1, 0, 1};

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int sum = 0;
            int count = 0;

            for (int k = 0; k < 9; k++)
            {
                int newRow = i + dr[k];
                int newCol = j + dc[k];

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols)
                {
                    sum += img[newRow][newCol];
                    count++;
                }
            }

            answer[i][j] = sum / count;
        }
    }

    return answer;
}

/*
    Example 1:

    Input:
    3 3
    1 1 1
    1 0 1
    1 1 1

    Output:
    0 0 0
    0 0 0
    0 0 0

    Explanation:

    For top-left cell (0, 0):

    Valid neighbours:
    1 1
    1 0

    Sum = 3
    Count = 4

    Average = 3 / 4 = 0

    For center cell (1, 1):

    Valid neighbours:
    1 1 1
    1 0 1
    1 1 1

    Sum = 8
    Count = 9

    Average = 8 / 9 = 0

    Every cell gets an average of 0.

    Example 2:

    Input:
    3 3
    100 200 100
    200 50 200
    100 200 100

    Output:
    137 141 137
    141 138 141
    137 141 137

    Explanation:
    Each output cell is the floor of the average
    of its valid neighbourhood.

    Time Complexity: O(rows * cols)
    Every cell is visited once.
    For every cell, exactly 9 positions are checked.
    Nine is a constant, so total complexity is O(rows * cols).

    Auxiliary Space: O(rows * cols)
    A result matrix of the same dimensions is created.
    Direction arrays use O(1) space.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Traverse each row.
    2. Print all elements.
    3. Move to the next line.

    Pattern:
    Nested Loop Traversal.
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

/*
    Example:

    Input:
    1 2
    3 4

    Output:
    1 2
    3 4

    Time Complexity: O(rows * cols)
    Every element is printed once.

    Auxiliary Space: O(1)
    No additional data structure is created.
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

    vector<vector<int>> img(rows, vector<int>(cols));

    cout << "Enter image values:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> img[i][j];
        }
    }

    vector<vector<int>> answer = imageSmoother(img);

    cout << "\nSmoothed Image:\n";
    printMatrix(answer);

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Visit surrounding neighbours of every cell.
    - Process 4 or 8 directions.
    - Ignore out-of-bound positions.
    - Calculate a value using neighbouring cells.

    Think:
    Direction Arrays + Boundary Checking.

    2. DIRECTION ARRAY FORMULAS

    dr = {-1, -1, -1, 0, 0, 0, 1, 1, 1}
    dc = {-1,  0,  1,-1, 0, 1,-1, 0, 1}

    newRow = i + dr[k]
    newCol = j + dc[k]

    Direction mapping:

    k = 0 -> Top-Left
    k = 1 -> Top
    k = 2 -> Top-Right
    k = 3 -> Left
    k = 4 -> Current Cell
    k = 5 -> Right
    k = 6 -> Bottom-Left
    k = 7 -> Bottom
    k = 8 -> Bottom-Right

    3. BOUNDARY CONDITION

    A neighbour is valid only if:

    newRow >= 0
    newRow < rows
    newCol >= 0
    newCol < cols

    Combined:

    newRow >= 0 && newRow < rows &&
    newCol >= 0 && newCol < cols

    Why?
    Matrix indices start from 0.
    Last valid row is rows - 1.
    Last valid column is cols - 1.

    4. DRY RUN

    Matrix:

    1 1 1
    1 0 1
    1 1 1

    Consider current cell:
    i = 0, j = 0

    Initial:
    sum = 0
    count = 0

    k = 0:
    newRow = -1
    newCol = -1
    Invalid.

    k = 1:
    newRow = -1
    newCol = 0
    Invalid.

    k = 2:
    newRow = -1
    newCol = 1
    Invalid.

    k = 3:
    newRow = 0
    newCol = -1
    Invalid.

    k = 4:
    newRow = 0
    newCol = 0
    Valid.
    sum = 1
    count = 1

    k = 5:
    newRow = 0
    newCol = 1
    Valid.
    sum = 2
    count = 2

    k = 6:
    newRow = 1
    newCol = -1
    Invalid.

    k = 7:
    newRow = 1
    newCol = 0
    Valid.
    sum = 3
    count = 3

    k = 8:
    newRow = 1
    newCol = 1
    Valid.
    sum = 3
    count = 4

    Final:
    sum = 3
    count = 4

    answer[0][0] = 3 / 4 = 0

    5. WHY USE A RESULT MATRIX?

    Suppose we directly modify img.

    When processing a cell, its neighbours might
    already have been modified.

    That would change the average calculation.

    Therefore:
    Read from original matrix.
    Write into separate result matrix.

    This preserves original values during processing.

    6. INTEGER DIVISION

    sum = 8
    count = 9

    sum / count = 0

    sum = 17
    count = 9

    sum / count = 1

    For non-negative integer values, integer division
    gives the floor of the average.

    7. COMPLEXITY

    Let:
    rows = Number of rows
    cols = Number of columns

    Time:
    O(rows * cols * 9)
    = O(rows * cols)

    Why?
    Every cell checks a fixed 9 positions.

    Auxiliary Space:
    O(rows * cols)

    Why?
    Result matrix stores one output per input cell.

    8. IMPORTANT OBSERVATIONS

    1. Every cell is processed independently.

    2. Current cell is included in the average.

    3. Corner cells have 4 valid positions.

    4. Non-corner boundary cells have 6 valid positions.

    5. Interior cells have 9 valid positions.

    6. Rectangular matrices are supported.

    7. Direction arrays avoid writing 9 separate
       neighbour conditions.

    8. Separate output matrix prevents modified values
       from affecting future calculations.

    9. COMMON MISTAKES

    1. Forgetting to include the current cell.
    2. Accessing neighbours before boundary checking.
    3. Using incorrect dr/dc combinations.
    4. Always dividing by 9, even at boundaries.
    5. Modifying original matrix while calculating.
    6. Confusing row and column offsets.
    7. Using floating-point rounding instead of
       integer division for this problem.

    Final Recall:

    Every cell:
    Initialize sum and count.
    Visit 9 directions.
    Validate coordinates.
    Accumulate valid values.
    Store sum / count.

    Core Pattern:
    Nested Traversal + Direction Arrays + Boundary Check.
*/
