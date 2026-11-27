
#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
using namespace std;

/*
Problem:
29_Equal_Row_And_Column_Pairs_LC_2352.cpp

Pattern:
Matrix + HashMap

Approach:
1. Convert every row into a unique string signature.
2. Store each row signature and its frequency in HashMap.
3. Convert every column into a string signature.
4. Find the column signature in HashMap.
5. Add its frequency to the answer.

Core Idea:
If a row and column contain exactly the same elements
in the same order, their signatures will be identical.

Time Complexity:
O(n²)

Auxiliary Space:
O(n²)

Learning:
1. Matrix Signature
2. HashMap Frequency
3. Row vs Column Comparison
4. String Serialization
*/

int equalPairs(const vector<vector<int>> &grid)
{
    int n = grid.size();

    if (n == 0)
    {
        return 0;
    }

    unordered_map<string, int> frequency;

    for (int i = 0; i < n; i++)
    {
        string signature;

        for (int j = 0; j < n; j++)
        {
            signature += to_string(grid[i][j]) + "#";
        }

        frequency[signature]++;
    }

    int answer = 0;

    for (int j = 0; j < n; j++)
    {
        string signature;

        for (int i = 0; i < n; i++)
        {
            signature += to_string(grid[i][j]) + "#";
        }

        answer += frequency[signature];
    }

    return answer;
}

/*
Example:

Input:

3
3 2 1
1 7 6
2 7 7

Output:
1

Explanation:

Rows:
R0 = [3, 2, 1]
R1 = [1, 7, 6]
R2 = [2, 7, 7]

Columns:
C0 = [3, 1, 2]
C1 = [2, 7, 7]
C2 = [1, 6, 7]

R2 and C1 are identical.

Therefore, answer = 1.


Dry Run:

Matrix:

3  2  1
1  7  6
2  7  7

Pass 1: Store Row Signatures

Row 0:
Signature = "3#2#1#"
frequency["3#2#1#"] = 1

Row 1:
Signature = "1#7#6#"
frequency["1#7#6#"] = 1

Row 2:
Signature = "2#7#7#"
frequency["2#7#7#"] = 1

HashMap:

"3#2#1#" -> 1
"1#7#6#" -> 1
"2#7#7#" -> 1

Pass 2: Compare Column Signatures

Column 0:
Signature = "3#1#2#"
Not found.
answer = 0

Column 1:
Signature = "2#7#7#"
Found with frequency 1.
answer = 0 + 1 = 1

Column 2:
Signature = "1#6#7#"
Not found.
answer = 1

Final Answer:
1


Pattern Recognition:

Use HashMap frequency when:
1. We need to compare repeated sequences.
2. Direct pairwise comparison is expensive.
3. We need to count matching occurrences.

Fast Recall:

Rows -> Create Signatures -> HashMap

Columns -> Create Signatures -> HashMap Lookup

Answer += frequency[columnSignature]


Complexity Analysis:

Row Processing:
n rows x n elements = O(n²)

Column Processing:
n columns x n elements = O(n²)

Total Time:
O(n²) average, assuming efficient HashMap operations
and bounded-cost string hashing per signature.

Auxiliary Space:
O(n²) for storing all row signatures.

Output Space:
O(1), only an integer answer is returned.


Edge Cases:

1. Single element matrix.
2. No matching row and column.
3. Multiple matching pairs.
4. Duplicate rows.
5. Duplicate columns.
6. Negative matrix values.
7. All rows and columns identical.


Common Mistakes:

1. Comparing rows and columns in different orders.
2. Forgetting to count duplicate row signatures.
3. Comparing only individual elements instead of sequences.
4. Using frequency[signature] for columns incorrectly.
5. Forgetting that one column can match multiple identical rows.


Revision Notes:

1. Convert every row into a signature.
2. Store signature frequencies in HashMap.
3. Convert each column into a signature.
4. Look up its frequency.
5. Add that frequency to the answer.

Important:
We add frequency, not just 1, because
multiple identical rows can match the same column.
*/

int main()
{
    int n;

    cin >> n;

    if (n <= 0)
    {
        cout << 0 << '\n';
        return 0;
    }

    vector<vector<int>> grid(n, vector<int>(n));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }

    cout << equalPairs(grid) << '\n';

    return 0;
}
