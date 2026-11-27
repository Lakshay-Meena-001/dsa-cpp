
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
32_Pascals_Triangle_II_LC_119.cpp

Pattern:
Dynamic Programming / Previous Row Dependency

Approach:
1. Start with the first row [1].
2. Generate the next row using the current row.
3. Initialize every new row with 1.
4. Calculate only the middle elements.
5. Replace currentRow with nextRow.
6. Return the required row.

Core Formula:
nextRow[j] = currentRow[j - 1] + currentRow[j]

Time Complexity:
O(rowIndex²)

Auxiliary Space:
O(rowIndex)

Learning:
1. Pascal's Triangle
2. Previous Row Dependency
3. Space Optimization
4. Building Only the Required Row
*/

vector<int> getRow(int rowIndex)
{
    vector<int> currentRow(1, 1);

    for (int i = 1; i <= rowIndex; i++)
    {
        vector<int> nextRow(i + 1, 1);

        for (int j = 1; j < i; j++)
        {
            nextRow[j] = currentRow[j - 1] + currentRow[j];
        }

        currentRow = nextRow;
    }

    return currentRow;
}

/*
Example:

Input:
rowIndex = 4

Output:
1 4 6 4 1


Dry Run:

Initial:
currentRow = [1]

Iteration 1:
row = 1

nextRow = [1, 1]

currentRow = [1, 1]

Iteration 2:
row = 2

nextRow = [1, 1, 1]

nextRow[1] = currentRow[0] + currentRow[1]
           = 1 + 1
           = 2

currentRow = [1, 2, 1]

Iteration 3:
row = 3

nextRow = [1, 1, 1, 1]

nextRow[1] = 1 + 2 = 3
nextRow[2] = 2 + 1 = 3

currentRow = [1, 3, 3, 1]

Iteration 4:
row = 4

nextRow = [1, 1, 1, 1, 1]

nextRow[1] = 1 + 3 = 4
nextRow[2] = 3 + 3 = 6
nextRow[3] = 3 + 1 = 4

currentRow = [1, 4, 6, 4, 1]

Return:
[1, 4, 6, 4, 1]


Pattern Recognition:

Use this approach when:
1. Only one specific Pascal row is required.
2. The next row depends on the previous row.
3. Storing the complete triangle is unnecessary.

Fast Recall:

Start:
currentRow = [1]

For every new row:
1. Create nextRow with all 1s.
2. Calculate middle elements.
3. Assign nextRow to currentRow.

Return currentRow.


Complexity Analysis:

Number of iterations:
rowIndex

Work per iteration:
O(rowIndex)

Total Time:
O(rowIndex²)

Auxiliary Space:
O(rowIndex), for currentRow and nextRow.

No complete triangle is stored.


Edge Cases:

1. rowIndex = 0 -> [1]
2. rowIndex = 1 -> [1, 1]
3. rowIndex = 2 -> [1, 2, 1]
4. Larger row indices.


Common Mistakes:

1. Starting row loop from 0 unnecessarily.
2. Incorrectly initializing nextRow size.
3. Calculating boundary elements again.
4. Using incorrect previous-row indices.
5. Confusing rowIndex with the number of rows.


Revision Notes:

1. Start with [1].
2. Generate one row at a time.
3. Initialize boundaries with 1.
4. Calculate middle values from adjacent previous values.
5. Keep only the latest row.
6. Return the requested row.

Important:
LC 118 generates the complete triangle.
LC 119 generates only the requested row.
*/

int main()
{
    int rowIndex;

    cin >> rowIndex;

    if (rowIndex < 0)
    {
        return 0;
    }

    vector<int> result = getRow(rowIndex);

    for (int value : result)
    {
        cout << value << " ";
    }

    cout << '\n';

    return 0;
}
