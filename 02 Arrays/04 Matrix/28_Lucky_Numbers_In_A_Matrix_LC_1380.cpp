
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

/*
Problem:
28_Lucky_Numbers_In_A_Matrix_LC_1380.cpp

Pattern:
Precomputation

Approach:
1. Find minimum element of every row.
2. Find maximum element of every column.
3. Traverse the matrix and find elements
   that are both row minimum and column maximum.

Core Idea:
A Lucky Number is an element that is the minimum
in its row and maximum in its column.

Time Complexity:
O(rows x cols)

Auxiliary Space:
O(rows + cols)

Learning:
1. Row Minimum Precomputation
2. Column Maximum Precomputation
3. Comparing Precomputed Information
*/

vector<int> luckyNumbers(const vector<vector<int>> &matrix)
{
    int rows = matrix.size();

    if (rows == 0 || matrix[0].empty())
    {
        return {};
    }

    int cols = matrix[0].size();

    vector<int> rowMin(rows, INT_MAX);
    vector<int> colMax(cols, INT_MIN);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            rowMin[i] = min(rowMin[i], matrix[i][j]);
        }
    }

    for (int j = 0; j < cols; j++)
    {
        for (int i = 0; i < rows; i++)
        {
            colMax[j] = max(colMax[j], matrix[i][j]);
        }
    }

    vector<int> answer;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j])
            {
                answer.push_back(matrix[i][j]);
            }
        }
    }

    return answer;
}

/*
Example:

Input:

3 3

3 7 8
9 11 13
15 16 17

Output:
15

Explanation:

Row Minimums:
rowMin = [3, 9, 15]

Column Maximums:
colMax = [15, 16, 17]

Matrix element 15:
It is the minimum in its row.
It is the maximum in its column.

Therefore, 15 is a Lucky Number.


Dry Run:

Matrix:

3   7   8
9   11  13
15  16  17

Pass 1: Row Minimums

Row 0: min(3, 7, 8) = 3
Row 1: min(9, 11, 13) = 9
Row 2: min(15, 16, 17) = 15

rowMin = [3, 9, 15]

Pass 2: Column Maximums

Column 0: max(3, 9, 15) = 15
Column 1: max(7, 11, 16) = 16
Column 2: max(8, 13, 17) = 17

colMax = [15, 16, 17]

Pass 3: Find Lucky Numbers

Check each matrix element against
its corresponding row minimum and column maximum.

matrix[2][0] = 15

rowMin[2] = 15
colMax[0] = 15

Both conditions are satisfied.

answer = [15]


Pattern Recognition:

Use Precomputation when:
1. The same information is needed repeatedly.
2. Calculating it again and again is inefficient.
3. We can calculate useful values once and reuse them.

Fast Recall:

Row Minimum  = min(all elements in that row)
Column Maximum = max(all elements in that column)

Lucky Number:
matrix[i][j] == rowMin[i]
AND
matrix[i][j] == colMax[j]


Complexity Analysis:

Pass 1:
O(rows x cols)

Pass 2:
O(rows x cols)

Pass 3:
O(rows x cols)

Total Time:
O(rows x cols)

Auxiliary Space:
rowMin = O(rows)
colMax = O(cols)

Total Auxiliary Space:
O(rows + cols)

Output Space:
O(k), where k is the number of lucky numbers.


Edge Cases:

1. Single element matrix.
2. Single row matrix.
3. Single column matrix.
4. No lucky number.
5. Negative matrix values.
6. Multiple lucky numbers, if input constraints allow them.
7. Empty matrix.


Common Mistakes:

1. Finding row maximum instead of row minimum.
2. Finding column minimum instead of column maximum.
3. Mixing row and column indices.
4. Recomputing minimum and maximum for every element.
5. Forgetting that both conditions must be satisfied.


Revision Notes:

1. First calculate every row minimum.
2. Then calculate every column maximum.
3. Traverse the matrix again.
4. Compare each element with its precomputed values.
5. Store elements satisfying both conditions.

Important:
Precomputation avoids repeatedly scanning
the same rows and columns.
*/

int main()
{
    int rows, cols;

    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        return 0;
    }

    vector<vector<int>> matrix(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> matrix[i][j];
        }
    }

    vector<int> answer = luckyNumbers(matrix);

    for (int value : answer)
    {
        cout << value << " ";
    }

    return 0;
}
