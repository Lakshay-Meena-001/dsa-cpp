
/*
03_Check_if_Array_is_Mountain.cpp

Question:
Check karo ki given array ek valid Mountain Array hai ya nahi.

Input:
arr = [1, 3, 5, 4, 2]

Output:
true
*/

#include <iostream>
#include <vector>
using namespace std;

bool validMountainArray(vector<int> &arr)
{
    int n = arr.size();

    // Mountain Array must contain at least 3 elements
    if (n < 3)
    {
        return false;
    }

    int i = 0;
    
    // Traverse the strictly increasing part
    while (i < n - 1 && arr[i] < arr[i + 1])
    {
        i++;
    }

    // Peak cannot be the first or last element
    if (i == 0 || i == n - 1)
    {
        return false;
    }

    // Traverse the strictly decreasing part
    while (i < n - 1 && arr[i] > arr[i + 1])
    {
        i++;
    }

    // Entire array must be traversed
    return i == n - 1;
}

int main()
{
    vector<int> arr = {1, 3, 5, 4, 2};

    cout << boolalpha << validMountainArray(arr);

    return 0;
}

/*
Pattern Used:
Linear Traversal + Two-Phase Direction Checking.

Step-by-Step Algorithm:
1. Calculate array size n.
2. If n < 3, return false.
3. Initialize i = 0.
4. Traverse the increasing part:
   - Continue while arr[i] < arr[i + 1].
   - Increment i.
5. If i == 0 or i == n - 1:
   - Peak is at an invalid position.
   - Return false.
6. Traverse the decreasing part:
   - Continue while arr[i] > arr[i + 1].
   - Increment i.
7. If i == n - 1, return true.
8. Otherwise, return false.

Dry Run:

arr = [1, 3, 5, 4, 2]
n = 5

Initial:
i = 0

Phase 1: Increasing Part

Iteration 1:
arr[0] = 1
arr[1] = 3

1 < 3 is true.
i = 1

Iteration 2:
arr[1] = 3
arr[2] = 5

3 < 5 is true.
i = 2

Iteration 3:
arr[2] = 5
arr[3] = 4

5 < 4 is false.

Increasing traversal stops.

Current i = 2.

Peak position check:
i != 0
i != n - 1

Peak is at a valid internal position.

Phase 2: Decreasing Part

Iteration 1:
arr[2] = 5
arr[3] = 4

5 > 4 is true.
i = 3

Iteration 2:
arr[3] = 4
arr[4] = 2

4 > 2 is true.
i = 4

Now i == n - 1.

Entire array follows:
Increasing → Decreasing

Return true.

Time Complexity: O(n)
Space Complexity: O(1)
*/
