
/*
07_Find_Fixed_Point_Linear_Search.cpp

Question:
Find an index i such that arr[i] == i.
If no fixed point exists, return -1.

Input:
arr = [-3, 0, 2, 4, 5, 6]

Output:
2
*/

#include <iostream>
#include <vector>
using namespace std;

int findFixedPoint(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        // Check whether element value equals its index
        if (arr[i] == i)
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {-3, 0, 2, 4, 5, 6};

    cout << findFixedPoint(arr);

    return 0;
}

/*
Pattern Used:
Linear Search + Index-Value Comparison.

Step-by-Step Algorithm:
1. Calculate array size n.
2. Traverse every index from 0 to n - 1.
3. Compare arr[i] with i.
4. If arr[i] == i:
   - Fixed point found.
   - Return i.
5. If no fixed point is found, return -1.

Dry Run:

arr = [-3, 0, 2, 4, 5, 6]

Initial:
n = 6

Iteration 1:
i = 0
arr[0] = -3

-3 == 0? No.

Iteration 2:
i = 1
arr[1] = 0

0 == 1? No.

Iteration 3:
i = 2
arr[2] = 2

2 == 2? Yes.

Fixed Point found.

Return index = 2.

Time Complexity: O(n)
Space Complexity: O(1)
*/
