
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
    Topic   : Matrix Modification
    File    : 08_Matrix_Modification.cpp

    Concepts:
    1. Swap Two Rows
    2. Swap Two Columns
    3. Reverse Every Row
    4. Reverse Every Column
    5. Replace Entire Row
    6. Replace Entire Column

    Pattern:
    In-place Modification

    Core Idea:
    Existing matrix ko directly modify karna.

    Fast Recall:
    Swap Rows    -> swap(matrix[row1], matrix[row2])
    Swap Columns -> Swap selected elements in every row.
    Reverse Rows -> reverse(row.begin(), row.end())
    Reverse Cols -> Two Pointers (top, bottom)
    Replace Row  -> matrix[row] = newRow
    Replace Col  -> Update selected column in every row.

    Important:
    Row operation = Horizontal modification.
    Column operation = Vertical modification.
*/

/*
    Function: printMatrix()

    Algorithm:
    1. Outer loop har row par iterate karta hai.
    2. Inner loop us row ke har element ko print karta hai.
    3. Har row ke baad newline print hota hai.

    Pattern:
    Nested Loop Traversal

    Fast Recall:
    Row-wise printing = Outer row, Inner column.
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
    1 2 3
    4 5 6

    Output:
    1 2 3
    4 5 6

    Time Complexity: O(rows * cols)
    Every element is printed once.

    Auxiliary Space: O(1)
    No additional data structure is created.
*/

/*
    Function: swapRows()

    Algorithm:
    1. Dono row indices identify karo.
    2. std::swap() se complete row vectors exchange karo.

    Pattern:
    In-place Swapping

    Fast Recall:
    Complete row is a vector.
    Therefore:
    swap(matrix[row1], matrix[row2]);

    Important:
    Row swap karne ke liye individual elements ko
    manually swap karne ki zaroorat nahi hai.
*/
void swapRows(vector<vector<int>> &matrix, int row1, int row2)
{
    swap(matrix[row1], matrix[row2]);
}

/*
    Example:
    Input:
    Matrix:
    1 2 3
    4 5 6

    swapRows(matrix, 0, 1);

    Output:
    4 5 6
    1 2 3

    Explanation:
    Complete row at index 0 and index 1 are exchanged.

    Time Complexity: O(cols)
    Swapping two row vectors exchanges their elements.
    For vector-based row storage, this is typically O(1)
    because vector swap exchanges internal ownership.

    More precisely:
    std::vector::swap is constant time with the standard
    allocator, so this operation is O(1).

    Auxiliary Space: O(1)
    No additional matrix or row is created.
*/

/*
    Function: swapColumns()

    Algorithm:
    1. Har row par iterate karo.
    2. Current row mein col1 aur col2 elements swap karo.
    3. Sabhi rows ke liye repeat karo.

    Pattern:
    Column-wise Traversal + In-place Swapping

    Fast Recall:
    swap(matrix[i][col1], matrix[i][col2]);

    Important:
    Column ek separate vector nahi hai.
    Isliye har row mein selected column elements
    individually swap karne padte hain.
*/
void swapColumns(vector<vector<int>> &matrix, int col1, int col2)
{
    int rows = matrix.size();

    for (int i = 0; i < rows; i++)
    {
        swap(matrix[i][col1], matrix[i][col2]);
    }
}

/*
    Example:
    Input:
    Matrix:
    1 2 3
    4 5 6

    swapColumns(matrix, 0, 2);

    Output:
    3 2 1
    6 5 4

    Explanation:
    Row 0: swap(1, 3)
    Row 1: swap(4, 6)

    Time Complexity: O(rows)
    One swap is performed for each row.

    Auxiliary Space: O(1)
    Only the loop variable is used.
*/

/*
    Function: reverseRows()

    Algorithm:
    1. Har row par iterate karo.
    2. std::reverse() se current row reverse karo.
    3. Sabhi rows ke liye repeat karo.

    Pattern:
    In-place Reversal

    Fast Recall:
    reverse(row.begin(), row.end());

    Important:
    Har row independently reverse hoti hai.
    Rows ka order change nahi hota.
*/
void reverseRows(vector<vector<int>> &matrix)
{
    for (auto &row : matrix)
    {
        reverse(row.begin(), row.end());
    }
}

/*
    Example:
    Input:
    Matrix:
    1 2 3
    4 5 6

    Output:
    3 2 1
    6 5 4

    Explanation:
    Row 0: 1 2 3 -> 3 2 1
    Row 1: 4 5 6 -> 6 5 4

    Time Complexity: O(rows * cols)
    Every element participates in row reversal.

    Auxiliary Space: O(1)
    std::reverse performs in-place reversal.
*/

/*
    Function: reverseColumns()

    Algorithm:
    1. Har column par iterate karo.
    2. top = 0 aur bottom = rows - 1 set karo.
    3. Top aur bottom positions ke elements swap karo.
    4. top++ aur bottom-- karo.
    5. Jab tak top < bottom, repeat karo.
    6. Next column par move karo.

    Pattern:
    Two Pointers + In-place Reversal

    Fast Recall:
    For each column:
    swap(matrix[top][j], matrix[bottom][j]);

    Important:
    Har column independently reverse hota hai.
    Columns ka order change nahi hota.
*/
void reverseColumns(vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    for (int j = 0; j < cols; j++)
    {
        int top = 0;
        int bottom = rows - 1;

        while (top < bottom)
        {
            swap(matrix[top][j], matrix[bottom][j]);

            top++;
            bottom--;
        }
    }
}

/*
    Example:
    Input:
    Matrix:
    1 2 3
    4 5 6
    7 8 9

    Output:
    7 8 9
    4 5 6
    1 2 3

    Explanation:
    Column 0: 1 4 7 -> 7 4 1
    Column 1: 2 5 8 -> 8 5 2
    Column 2: 3 6 9 -> 9 6 3

    Dry Run for column 0:
    top = 0, bottom = 2
    swap(1, 7)

    top = 1, bottom = 1
    Stop because top < bottom is false.

    Time Complexity: O(rows * cols)
    Each column requires O(rows) swaps/comparisons.
    This is repeated for all cols columns.

    Auxiliary Space: O(1)
    Only two pointers and loop variables are used.
*/

/*
    Function: replaceRow()

    Algorithm:
    1. Target row index identify karo.
    2. New row vector ko existing row assign karo.
    3. Old row ke elements replace ho jayenge.

    Pattern:
    Direct Row Assignment

    Fast Recall:
    matrix[row] = newRow;

    Important:
    newRow ka size matrix ke column count ke equal hona
    chahiye, taaki matrix rectangular hi rahe.
*/
void replaceRow(vector<vector<int>> &matrix, int row, const vector<int> &newRow)
{
    matrix[row] = newRow;
}

/*
    Example:
    Input:
    Matrix:
    1 2 3
    4 5 6

    newRow = {100, 100, 100}
    replaceRow(matrix, 0, newRow);

    Output:
    100 100 100
    4   5   6

    Explanation:
    Row at index 0 is completely replaced.

    Time Complexity: O(cols)
    The new row's elements are copied into the target row.

    Auxiliary Space: O(cols) for the copied row contents.
    The function receives newRow by const reference,
    but assigning it to matrix[row] copies its elements.
*/

/*
    Function: replaceColumn()

    Algorithm:
    1. Har row par iterate karo.
    2. Current row ke selected column mein
       newColumn[i] assign karo.
    3. Sabhi rows ke liye repeat karo.

    Pattern:
    Column-wise Update

    Fast Recall:
    matrix[i][col] = newColumn[i];

    Important:
    newColumn ka size rows ke equal hona chahiye.
    Column ko directly vector assignment nahi kar sakte,
    kyunki vector<vector<int>> mein columns separate
    vectors ke form mein stored nahi hote.
*/
void replaceColumn(vector<vector<int>> &matrix, int col, const vector<int> &newColumn)
{
    int rows = matrix.size();

    for (int i = 0; i < rows; i++)
    {
        matrix[i][col] = newColumn[i];
    }
}

/*
    Example:
    Input:
    Matrix:
    1 2 3
    4 5 6
    7 8 9

    newColumn = {100, 200, 300}
    replaceColumn(matrix, 1, newColumn);

    Output:
    1 100 3
    4 200 6
    7 300 9

    Explanation:
    Column 1 is replaced element by element.

    Time Complexity: O(rows)
    One assignment is performed for each row.

    Auxiliary Space: O(1)
    The new column is passed by const reference.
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

    cout << "\nOriginal Matrix:\n";
    printMatrix(matrix);

    /*
        Swap first and last rows.
        Valid even when there is only one row.
    */
    swapRows(matrix, 0, rows - 1);

    cout << "\nAfter Swapping First and Last Row:\n";
    printMatrix(matrix);

    /*
        Swap first and last columns.
        Valid even when there is only one column.
    */
    swapColumns(matrix, 0, cols - 1);

    cout << "\nAfter Swapping First and Last Column:\n";
    printMatrix(matrix);

    /*
        Reverse every row independently.
    */
    reverseRows(matrix);

    cout << "\nAfter Reversing Every Row:\n";
    printMatrix(matrix);

    /*
        Reverse every column independently.
    */
    reverseColumns(matrix);

    cout << "\nAfter Reversing Every Column:\n";
    printMatrix(matrix);

    /*
        Replace first row with 100.
    */
    vector<int> newRow(cols, 100);

    replaceRow(matrix, 0, newRow);

    cout << "\nAfter Replacing First Row:\n";
    printMatrix(matrix);

    /*
        Replace first column with 999.
    */
    vector<int> newColumn(rows, 999);

    replaceColumn(matrix, 0, newColumn);

    cout << "\nAfter Replacing First Column:\n";
    printMatrix(matrix);

    return 0;
}

/*
                    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If the question asks:
    - Exchange two rows or columns.
    - Reverse rows or columns.
    - Update an entire row or column.
    - Modify the existing matrix.

    Think:
    In-place Modification.

    2. OPERATION-WISE FAST RECALL

    A. Swap Rows

    swap(matrix[row1], matrix[row2]);

    Why?
    Each row is itself a vector.


    B. Swap Columns

    for (int i = 0; i < rows; i++)
    {
        swap(matrix[i][col1], matrix[i][col2]);
    }

    Why?
    A column is distributed across multiple row vectors.


    C. Reverse Rows

    for (auto& row : matrix)
    {
        reverse(row.begin(), row.end());
    }

    Why?
    Each row can be reversed independently.


    D. Reverse Columns

    For each column:
    top = 0
    bottom = rows - 1

    while (top < bottom):
        swap(matrix[top][j], matrix[bottom][j])
        top++
        bottom--

    Why?
    Two pointers move towards the center.


    E. Replace Row

    matrix[row] = newRow;

    Why?
    A complete row is a vector.


    F. Replace Column

    for (int i = 0; i < rows; i++)
    {
        matrix[i][col] = newColumn[i];
    }

    Why?
    A column is not stored as a separate vector.


    3. DRY RUN: REVERSE EVERY COLUMN

    Initial Matrix:

    1 2 3
    4 5 6
    7 8 9

    Column 0:

    top = 0, bottom = 2
    swap(1, 7)

    Matrix:

    7 2 3
    4 5 6
    1 8 9

    top = 1, bottom = 1
    Stop.

    Column 1:

    top = 0, bottom = 2
    swap(2, 8)

    Matrix:

    7 8 3
    4 5 6
    1 2 9

    Column 2:

    top = 0, bottom = 2
    swap(3, 9)

    Final Matrix:

    7 8 9
    4 5 6
    1 2 3


    4. COMPLETE PROGRAM SAMPLE

    Input:

    2 3
    1 2 3
    4 5 6

    Output:

    Original Matrix:
    1 2 3
    4 5 6

    After Swapping First and Last Row:
    4 5 6
    1 2 3

    After Swapping First and Last Column:
    6 5 4
    3 2 1

    After Reversing Every Row:
    4 5 6
    1 2 3

    After Reversing Every Column:
    1 2 3
    4 5 6

    After Replacing First Row:
    100 100 100
    4   5   6

    After Replacing First Column:
    999 100 100
    999 5   6


    5. TIME AND SPACE COMPLEXITY SUMMARY

    Let rows = number of rows
        cols = number of columns

    Function                  Time          Auxiliary Space

    printMatrix               O(rows*cols)  O(1)
    swapRows                  O(1)*         O(1)
    swapColumns               O(rows)       O(1)
    reverseRows               O(rows*cols)  O(1)
    reverseColumns            O(rows*cols)  O(1)
    replaceRow                O(cols)       O(1)**
    replaceColumn             O(rows)       O(1)

    * std::vector::swap is O(1) with the standard
      allocator. It exchanges vector ownership, not
      each individual element.

    ** The function's auxiliary space is O(1), but
       assigning the row copies O(cols) elements into
       the existing matrix storage. The supplied newRow
       is additional input storage, not function-created
       auxiliary storage.

    Note:
    These complexities describe individual operations,
    not the complete main() sequence.


    6. IMPORTANT EDGE CASES

    1. Single row:
       Row reversal and column operations should work.

    2. Single column:
       Column reversal should work.

    3. Single element:
       All operations should remain valid.

    4. Rectangular matrix:
       All six operations should work when dimensions
       and indices are valid.

    5. Invalid row/column index:
       Accessing an invalid index causes undefined
       behavior. Validate indices when accepting them
       from user input.

    6. Replacement size:
       newRow.size() must equal cols.
       newColumn.size() must equal rows.

    7. Empty matrix:
       reverseColumns() accesses matrix[0], so it
       requires a non-empty matrix. main() validates
       positive dimensions before calling it.

    7. IMPORTANT INTERVIEW OBSERVATIONS

    1. Row and column operations are not symmetric
       in implementation because of vector<vector<int>>
       storage.

    2. Swapping two rows is O(1) with vector::swap,
       while swapping two columns is O(rows).

    3. Reversing rows and reversing columns both take
       O(rows * cols).

    4. In-place means modifying the original matrix
       without constructing another matrix.

    5. A const reference is used for read-only input.
       A non-const reference is used when modification
       is required.

    6. Replacement is not the same as swapping:
       replacement overwrites existing values.

    Final Recall:

    Row = Complete vector
    Column = One element from every row

    Row operation:
    Work directly with matrix[row].

    Column operation:
    Iterate over rows and access matrix[i][col].

*/
