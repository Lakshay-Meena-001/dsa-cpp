
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
Merge Similar Items - LeetCode 2363

Pattern:
Direct Addressing + Frequency Aggregation

Approach:

1. Create a frequency array of size 1001.
2. Traverse items1 and add each weight at its value index.
3. Traverse items2 and add each weight at its value index.
4. Traverse the frequency array in increasing order.
5. Add entries with non-zero weights to the answer.

Core Idea:

The value itself acts as an array index.

weight[value] stores the total weight
associated with that value across both inputs.

Time Complexity:
O(n + m + U)

Auxiliary Space:
O(U)

n = items1 size
m = items2 size
U = maximum possible value (1000)

Learning:
1. Direct Addressing
2. Frequency Array
3. Aggregation
4. Bounded Value Optimization
*/

vector<vector<int>> mergeSimilarItems(
    vector<vector<int>> &items1,
    vector<vector<int>> &items2)
{
    vector<int> weight(1001, 0);

    for (const auto &item : items1)
    {
        int value = item[0];
        int w = item[1];

        weight[value] += w;
    }

    for (const auto &item : items2)
    {
        int value = item[0];
        int w = item[1];

        weight[value] += w;
    }

    vector<vector<int>> answer;

    for (int value = 1; value <= 1000; value++)
    {
        if (weight[value] != 0)
        {
            answer.push_back({value, weight[value]});
        }
    }

    return answer;
}

/*
Example:

Input:

items1 = [[1,1], [4,5], [3,8]]

items2 = [[3,1], [1,5]]


Step 1: Process items1

value = 1 -> weight[1] = 1
value = 4 -> weight[4] = 5
value = 3 -> weight[3] = 8


Step 2: Process items2

value = 3 -> weight[3] = 9
value = 1 -> weight[1] = 6


Final Relevant Array Values:

weight[1] = 6
weight[3] = 9
weight[4] = 5


Step 3: Build Answer

Scan from value 1 to 1000.

value = 1 -> [1,6]
value = 3 -> [3,9]
value = 4 -> [4,5]

Output:

[[1,6], [3,9], [4,5]]


Why Is the Output Sorted?

Because we scan the frequency array
from index 1 to index 1000.

Smaller indices are processed first.


Pattern Recognition:

Use Direct Addressing when:

1. Values belong to a small bounded range.
2. Values can directly represent array indices.
3. We need frequency counting or aggregation.
4. Sorted output can be obtained by scanning indices.


Complexity Analysis:

Processing items1:
O(n)

Processing items2:
O(m)

Scanning frequency array:
O(U)

Total Time:
O(n + m + U)

Auxiliary Space:
O(U) for the frequency array.

Output Space:
O(k), where k is the number of distinct values.


Edge Cases:

1. Both input arrays are empty.
2. Both arrays contain the same value.
3. No values overlap between arrays.
4. Values are already sorted.
5. Values appear in different orders.
6. A value appears multiple times.


Common Mistakes:

1. Using a map unnecessarily when values are bounded.
2. Forgetting to aggregate weights from both arrays.
3. Returning values in insertion order instead of sorted order.
4. Using an array that is too small for the maximum value.


Revision Notes:

Bounded values:
Use an array.

Unbounded or sparse values:
Consider unordered_map or map.

Need sorted output:
Scan the array in increasing index order.

Core Formula:

weight[value] += itemWeight

The value acts as the key.
The array stores the aggregated weight.
*/

int main()
{
    vector<vector<int>> items1 =
        {
            {1, 1},
            {4, 5},
            {3, 8}};

    vector<vector<int>> items2 =
        {
            {3, 1},
            {1, 5}};

    vector<vector<int>> answer =
        mergeSimilarItems(items1, items2);

    for (const auto &item : answer)
    {
        cout << "[" << item[0]
             << ", " << item[1] << "] ";
    }

    cout << '\n';

    return 0;
}
