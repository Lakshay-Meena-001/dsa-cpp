
#include <iostream>
#include <vector>
using namespace std;

/*
    Problem : Matrix Diagonal Sum
    LeetCode : 1572

    Pattern:
    Diagonal Traversal + Conditional Counting

    Concepts:
    1. Main Diagonal
    2. Secondary Diagonal
    3. Center Element
    4. Avoid Double Counting

    Core Idea:

    Main Diagonal:
    matrix[i][i]

    Secondary Diagonal:
    matrix[i][n - 1 - i]

    Fast Recall:
    Main Diagonal     = (i, i)
    Secondary Diagonal = (i, n - 1 - i)

    Important:
    For odd-sized matrices, both diagonals intersect
    at the center element.

    Add the secondary diagonal element only when
    it is different from the main diagonal element.

    Time: O(n)
    Auxiliary Space: O(1)
*/

/*
    Function: diagonalSum()

    Algorithm:

    Step 1:
    Get the matrix size n.

    Step 2:
    Initialize sum = 0.

    Step 3:
    Traverse every row using one loop.

    Step 4:
    Add the main diagonal element:
    matrix[i][i]

    Step 5:
    Calculate secondary diagonal column:
    n - 1 - i

    Step 6:
    Check whether both diagonal positions are different.

    Step 7:
    If different, add secondary diagonal element.

    Step 8:
    Return total sum.

    Pattern:
    Single Loop + Two Diagonal Coordinate Formulas.

    Fast Recall:
    sum += matrix[i][i];

    if (i != n - 1 - i)
        sum += matrix[i][n - 1 - i];

    Why the condition?
    When n is odd, the center element belongs to
    both diagonals. Adding it twice would be incorrect.
*/
long long diagonalSum(const vector<vector<int>> &matrix)
{
    int n = matrix.size();

    long long sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += matrix[i][i];

        if (i != n - 1 - i)
        {
            sum += matrix[i][n - 1 - i];
        }
    }

    return sum;
}

/*
    Example 1: Odd-sized Matrix

    Input:
    1 2 3
    4 5 6
    7 8 9

    Main Diagonal:
    1 + 5 + 9 = 15

    Secondary Diagonal:
    3 + 5 + 7 = 15

    Center element:
    5

    Correct Sum:
    15 + 15 - 5 = 25

    Output:
    25

    Explanation:
    Center element 5 is shared by both diagonals.
    It must be counted only once.

    Example 2: Even-sized Matrix

    Input:
    1 2 3 4
    5 6 7 8
    9 10 11 12
    13 14 15 16

    Main Diagonal:
    1 + 6 + 11 + 16 = 34

    Secondary Diagonal:
    4 + 7 + 10 + 13 = 34

    Output:
    68

    Explanation:
    Even-sized matrices have no common center cell.
    Every diagonal element is counted once.

    Time Complexity: O(n)
    One loop runs n times.
    Two constant-time accesses happen per iteration.

    Auxiliary Space: O(1)
    Only sum and loop variable are used.
*/

int main()
{
    int n;

    cout << "Enter matrix size: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid matrix size.\n";
        return 0;
    }

    vector<vector<int>> matrix(n, vector<int>(n));

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> matrix[i][j];
        }
    }

    cout << "Diagonal Sum: " << diagonalSum(matrix) << '\n';

    return 0;
}

/*
    COMPLETE REVISION NOTES

    1. PATTERN RECOGNITION

    If a problem asks:
    - Sum both diagonals.
    - Traverse main and secondary diagonals.
    - Avoid counting their intersection twice.

    Think:
    Diagonal Traversal + Conditional Counting.

    2. IMPORTANT FORMULAS

    Main Diagonal:
    matrix[i][i]

    Secondary Diagonal:
    matrix[i][n - 1 - i]

    Condition to avoid duplicate:
    i != n - 1 - i

    3. DRY RUN: ODD MATRIX

    Matrix:
    1 2 3
    4 5 6
    7 8 9

    n = 3
    sum = 0

    Iteration 1:
    i = 0

    Main:
    matrix[0][0] = 1

    Secondary:
    matrix[0][2] = 3

    Condition:
    0 != 2

    sum = 0 + 1 + 3 = 4

    Iteration 2:
    i = 1

    Main:
    matrix[1][1] = 5

    Secondary:
    matrix[1][1] = 5

    Condition:
    1 != 1 is false.

    Secondary element is not added again.

    sum = 4 + 5 = 9

    Iteration 3:
    i = 2

    Main:
    matrix[2][2] = 9

    Secondary:
    matrix[2][0] = 7

    Condition:
    2 != 0

    sum = 9 + 9 + 7 = 25

    Final Answer:
    25

    4. WHY DOES THE CONDITION WORK?

    Odd-sized matrix:
    Both diagonals intersect at one center cell.

    For n = 3:
    Center position = (1, 1)

    For n = 5:
    Center position = (2, 2)

    General center position:
    (n / 2, n / 2)

    Even-sized matrix:
    There is no single common center cell.

    Therefore, both diagonals can be added independently.

    5. COMPLEXITY

    Time:
    O(n)

    Why?
    One loop processes each row exactly once.

    Auxiliary Space:
    O(1)

    Why?
    Only one sum variable and one loop variable.

    Note:
    Input matrix storage is O(n²), but it is not
    additional space used by diagonalSum().

    6. COMMON MISTAKES

    1. Using matrix[i][n-i] instead of matrix[i][n-1-i].
    2. Counting the center element twice.
    3. Using two separate nested loops unnecessarily.
    4. Forgetting that diagonal indices are valid
       for square matrices.
    5. Using an insufficiently wide sum type for
       large accumulated values.

    Final Recall:

    Main = matrix[i][i]
    Secondary = matrix[i][n-1-i]

    Odd n:
    Avoid counting center twice.

    Even n:
    No common center element.

    One loop is sufficient.
*/
