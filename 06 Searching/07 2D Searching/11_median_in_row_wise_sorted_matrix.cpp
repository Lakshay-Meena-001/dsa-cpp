
/*
Question:
Given a matrix where each row is sorted
in ascending order, find the median.

Input:
matrix = {
    {1, 3, 5},
    {2, 6, 9},
    {3, 6, 9}
}

Output:
5

Approach:
Binary Search on Answer.

1. Find the minimum and maximum values.
2. Calculate the required median position.
3. Choose mid between minimum and maximum.
4. Count elements <= mid using upper_bound()
   in every row.
5. If count is smaller than required position,
   search the right half.
6. Otherwise, search the left half.

The smallest value having count >= required
position is the median.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int countSmallerEqual(vector<vector<int>> &matrix, int mid)
{
    int rows = matrix.size();

    int count = 0;

    for (int i = 0; i < rows; i++)
    {
        count += upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin();
    }

    return count;
}

int findMedian(vector<vector<int>> &matrix)
{
    int rows = matrix.size();
    int cols = matrix[0].size();

    int low = matrix[0][0];
    int high = matrix[0][cols - 1];

    for (int i = 1; i < rows; i++)
    {
        low = min(low, matrix[i][0]);
        high = max(high, matrix[i][cols - 1]);
    }

    int required = (rows * cols) / 2 + 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        int count = countSmallerEqual(matrix, mid);

        if (count < required)
        {
            low = mid + 1;
        }
        else
        {
            high = mid;
        }
    }

    return low;
}

int main()
{
    vector<vector<int>> matrix = {
        {1, 3, 5},
        {2, 6, 9},
        {3, 6, 9}};

    cout << findMedian(matrix);

    return 0;
}

/*
Pattern Used:
Binary Search on Answer + Upper Bound.

Step-by-Step Algorithm:
1. Find the smallest element in the matrix.
2. Find the largest element in the matrix.
3. Calculate required median position:
   required = (rows * cols) / 2 + 1
4. Apply Binary Search between low and high.
5. For every mid:
   - Count elements <= mid in each row.
   - Use upper_bound() because rows are sorted.
6. If count < required:
   - Move right.
   - low = mid + 1
7. Otherwise:
   - Move left.
   - high = mid
8. Return low.

Dry Run:
matrix = {
    {1, 3, 5},
    {2, 6, 9},
    {3, 6, 9}
}

Total elements = 9
required = 9 / 2 + 1 = 5

low = 1
high = 9

Iteration 1:
mid = 5

Row 1: [1, 3, 5]
Elements <= 5 = 3

Row 2: [2, 6, 9]
Elements <= 5 = 1

Row 3: [3, 6, 9]
Elements <= 5 = 1

Total count = 5

5 >= required (5)
high = 5

Iteration 2:
low = 1
high = 5
mid = 3

Row 1: Elements <= 3 = 2
Row 2: Elements <= 3 = 1
Row 3: Elements <= 3 = 1

Total count = 4

4 < required (5)
low = 4

Iteration 3:
low = 4
high = 5
mid = 4

Row 1: Elements <= 4 = 2
Row 2: Elements <= 4 = 1
Row 3: Elements <= 4 = 1

Total count = 4

4 < required (5)
low = 5

Now:
low = 5
high = 5

Loop ends.

Return 5.

Time Complexity:
Let V = maximum value - minimum value + 1.

Each Binary Search iteration:
O(rows * log(cols))

Total:
O(rows * log(cols) * log(V))

Space Complexity:
O(1) auxiliary space.

Important:
1. Every row must be sorted.
2. Columns need not be sorted.
3. upper_bound() counts elements <= mid.
4. Duplicates are counted separately.
5. This implementation follows the usual GFG
   odd-sized matrix median convention.

Learning:
Median can be found without sorting all elements.

Convert the median problem into finding the
smallest value whose count of smaller-or-equal
elements reaches the middle position.
*/
