
/*
04_Find_Mountain_Peak_Linear_Search.cpp

Question:
Given a valid Mountain Array, find its peak index.

Input:
arr = [1, 3, 5, 8, 6, 4, 2]

Output:
3
*/

#include <iostream>
#include <vector>
using namespace std;

int findMountainPeak(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n - 1; i++)
    {
        // First decreasing point identifies the peak
        if (arr[i] > arr[i + 1])
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {1, 3, 5, 8, 6, 4, 2};

    int peakIndex = findMountainPeak(arr);

    cout << "Peak Index: " << peakIndex << endl;

    if (peakIndex != -1)
    {
        cout << "Peak Element: " << arr[peakIndex];
    }

    return 0;
}

/*
Pattern Used:
Linear Search + Mountain Direction Change.

Step-by-Step Algorithm:
1. Calculate array size n.
2. Traverse from index 0 to n - 2.
3. Compare arr[i] with arr[i + 1].
4. If arr[i] > arr[i + 1]:
   - Increasing direction has changed to decreasing.
   - Current index is the peak index.
   - Return i.
5. If no such index is found, return -1.

Dry Run:

arr = [1, 3, 5, 8, 6, 4, 2]

Initial:
n = 7

Iteration 1:
i = 0
arr[0] = 1
arr[1] = 3

1 > 3 is false.
Continue.

Iteration 2:
i = 1
arr[1] = 3
arr[2] = 5

3 > 5 is false.
Continue.

Iteration 3:
i = 2
arr[2] = 5
arr[3] = 8

5 > 8 is false.
Continue.

Iteration 4:
i = 3
arr[3] = 8
arr[4] = 6

8 > 6 is true.

Peak found.

Return index = 3.

Peak Element = arr[3] = 8.

Time Complexity: O(n)
Space Complexity: O(1)
*/
