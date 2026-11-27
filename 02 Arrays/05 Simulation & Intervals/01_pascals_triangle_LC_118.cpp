
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
31_Pascals_Triangle_LC_118.cpp

Pattern:
Dynamic Programming / Previous Row Dependency

Approach:
1. Generate each row with row + 1 elements.
2. Initialize all elements with 1.
3. Calculate middle elements using the previous row.
4. Store the current row in the result.

Core Formula:
currentRow[j] = previousRow[j - 1] + previousRow[j]

Time Complexity:
O(numRows²)

Auxiliary Space:
O(1), excluding the output matrix.

Learning:
1. Pascal's Triangle
2. Previous Row Dependency
3. 2D Vector Construction
4. Boundary Initialization
*/

vector<vector<int>> generate(int numRows)
{
    vector<vector<int>> result;

    for (int i = 0; i < numRows; i++)
    {
        vector<int> currentRow(i + 1, 1);

        for (int j = 1; j < i; j++)
        {
            currentRow[j] = result[i - 1][j - 1] + result[i - 1][j];
        }

        result.push_back(currentRow);
    }

    return result;
}

/*
Example:

Input:
numRows = 5

Output:

1
1 1
1 2 1
1 3 3 1
1 4 6 4 1


Dry Run:

Row 0:
currentRow = [1]
No middle elements.
result = [[1]]

Row 1:
currentRow = [1, 1]
No middle elements.
result = [[1], [1, 1]]

Row 2:
Initially:
currentRow = [1, 1, 1]

Middle element:
currentRow[1] = result[1][0] + result[1][1]
              = 1 + 1
              = 2

Current row:
[1, 2, 1]

Row 3:
Initially:
currentRow = [1, 1, 1, 1]

Middle elements:

currentRow[1] = 1 + 2 = 3
currentRow[2] = 2 + 1 = 3

Current row:
[1, 3, 3, 1]

Row 4:
Initially:
currentRow = [1, 1, 1, 1, 1]

Middle elements:

currentRow[1] = 1 + 3 = 4
currentRow[2] = 3 + 3 = 6
currentRow[3] = 3 + 1 = 4

Current row:
[1, 4, 6, 4, 1]


Pattern Recognition:

Every row follows three rules:

1. First element is always 1.
2. Last element is always 1.
3. Every middle element is the sum of
   the two elements directly above it.

Fast Recall:

currentRow[j] =
previousRow[j - 1] + previousRow[j]


Complexity Analysis:

Total elements generated:

1 + 2 + 3 + ... + numRows

Time Complexity:
O(numRows²)

Auxiliary Space:
O(1), excluding the output matrix.

Output Space:
O(numRows²), because all rows are stored.


Edge Cases:

1. numRows = 0 -> Empty result.
2. numRows = 1 -> [1].
3. numRows = 2 -> [1], [1, 1].
4. Larger row counts.


Common Mistakes:

1. Initializing currentRow with incorrect size.
2. Starting the middle loop from 0.
3. Going beyond j < row.
4. Accessing the previous row incorrectly.
5. Forgetting that boundary elements are always 1.


Revision Notes:

1. Create a row containing row + 1 elements.
2. Initialize every element with 1.
3. Calculate only the middle elements.
4. Use the previous row to calculate current values.
5. Push the completed row into result.

Important:
The previous row must already exist before
calculating the middle elements of the current row.
*/

int main()
{
    int numRows;

    cin >> numRows;

    if (numRows < 0)
    {
        return 0;
    }

    vector<vector<int>> result = generate(numRows);

    for (const auto &row : result)
    {
        for (int value : row)
        {
            cout << value << " ";
        }

        cout << '\n';
    }

    return 0;
}
