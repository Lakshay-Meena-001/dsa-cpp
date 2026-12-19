
/*
Question:
Given an n x n matrix where each row and
each column is sorted in ascending order.

Find the k-th smallest element in the matrix.

Note:
If duplicate elements exist, count each occurrence
separately.

Input:
matrix = {
    { 1,  5,  9},
    {10, 11, 13},
    {12, 13, 15}
}

k = 8

Output:
13

Approach:
Binary Search on Answer.

Search between the smallest and largest
matrix values.

For every mid, count how many elements
are smaller than or equal to mid.

If count < k:
    Search in the right half.

Otherwise:
    Search in the left half, including mid.

The smallest value with count >= k
is the required answer.
*/

#include <iostream>
#include <vector>
using namespace std;

int countSmallerEqual(vector<vector<int>> &matrix, int mid)
{
    int n = matrix.size();

    int row = n - 1;
    int col = 0;

    int count = 0;

    while (row >= 0 && col < n)
    {
        if (matrix[row][col] <= mid)
        {
            count += row + 1;
            col++;
        }
        else
        {
            row--;
        }
    }

    return count;
}

int kthSmallest(vector<vector<int>> &matrix, int k)
{
    int n = matrix.size();

    int low = matrix[0][0];
    int high = matrix[n - 1][n - 1];

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        int count = countSmallerEqual(matrix, mid);

        if (count < k)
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
        {1, 5, 9},
        {10, 11, 13},
        {12, 13, 15}};

    int k = 8;

    cout << kthSmallest(matrix, k);

    return 0;
}

/*
Pattern Used:
Binary Search on Answer + Staircase Counting.

Step-by-Step Algorithm:

1. Initialize low with the smallest matrix element.
2. Initialize high with the largest matrix element.
3. Calculate mid.
4. Count elements <= mid using staircase traversal.
5. If count < k:
   - The k-th smallest element is greater than mid.
   - Update low = mid + 1.
6. Otherwise:
   - The answer may be mid or smaller.
   - Update high = mid.
7. When low == high, return low.

Count Smaller Equal Function:

1. Start from bottom-left.
2. If current element <= mid:
   - All elements above it in the same column
     are also <= mid.
   - Add row + 1 to count.
   - Move right.
3. Otherwise:
   - Move one row up.
4. Return count.

Dry Run:

matrix = {
    { 1,  5,  9},
    {10, 11, 13},
    {12, 13, 15}
}

k = 8

Initial:
low = 1
high = 15

Iteration 1:
mid = 1 + (15 - 1) / 2 = 8

Count elements <= 8:

(2,0) = 12 > 8 -> Up
(1,0) = 10 > 8 -> Up
(0,0) = 1 <= 8 -> Count += 1
(0,1) = 5 <= 8 -> Count += 1
(0,2) = 9 > 8 -> Up and stop

count = 2

2 < 8
low = 9

Iteration 2:
low = 9, high = 15
mid = 12

Count elements <= 12:

(2,0) = 12 -> Count += 3
(2,1) = 13 > 12 -> Up
(1,1) = 11 -> Count += 2
(1,2) = 13 > 12 -> Up
(0,2) = 9 -> Count += 1

count = 6

6 < 8
low = 13

Iteration 3:
low = 13, high = 15
mid = 14

Count elements <= 14:

(2,0) = 12 -> Count += 3
(2,1) = 13 -> Count += 3
(2,2) = 15 > 14 -> Up
(1,2) = 13 -> Count += 2

count = 8

8 >= 8
high = 14

Iteration 4:
low = 13, high = 14
mid = 13

Count elements <= 13:

(2,0) = 12 -> Count += 3
(2,1) = 13 -> Count += 3
(2,2) = 15 > 13 -> Up
(1,2) = 13 -> Count += 2

count = 8

8 >= 8
high = 13

Now:
low = 13
high = 13

Loop ends.

Return 13.

Time Complexity:

Binary Search on value range:
O(log(maxValue - minValue + 1))

Counting each mid:
O(n)

Total:
O(n * log(maxValue - minValue + 1))

Space Complexity:
O(1)

Important:
1. Matrix rows and columns must both be sorted
   in ascending order.
2. Duplicates must be counted separately.
3. We search on values, not matrix indices.
4. Count function counts elements <= mid.
5. The condition count < k moves right.
6. The condition count >= k keeps mid as a
   possible answer.
7. The code assumes a non-empty square matrix
   and valid k.

Learning:
Binary Search does not always have to operate
on array indices.

When we can efficiently answer a question like
"How many elements are <= mid?", we can search
for the smallest value satisfying a condition.

This is Binary Search on Answer.
*/
