
#include <iostream>
#include <vector>
using namespace std;

int findRangeEnd(vector<int> &arr, int target)
{
    int index = 0;

    // Expand range until value >= target.
    while (index < arr.size() && arr[index] < target)
    {
        index++;
    }

    if (index == arr.size())
        return -1;

    return index;
}

int main()
{
    vector<int> arr = {1, 2, 4, 8, 16, 32, 64};
    int target = 16;

    int end = findRangeEnd(arr, target);

    if (end != -1)
        cout << "Range: 0 to " << end;
    else
        cout << "Target is outside the available array";

    return 0;
}

/*
Pattern Used:
Linear Expansion

Step-by-Step Algorithm:
1. Start from index 0.
2. Move right while arr[index] < target.
3. Stop when arr[index] >= target.
4. Return index as the range's ending position.

Code Breakdown:
1. index = 0: Starting position.
2. while: Checks whether current value is smaller than target.
3. index++: Expands the range one position at a time.
4. Boundary check: Prevents accessing beyond the vector.
5. return index: Gives the ending index of the range.

Dry Run:
Array = [1, 2, 4, 8, 16, 32, 64]
Target = 16

index = 0 -> value = 1  -> smaller, move
index = 1 -> value = 2  -> smaller, move
index = 2 -> value = 4  -> smaller, move
index = 3 -> value = 8  -> smaller, move
index = 4 -> value = 16 -> stop

Answer: Range [0, 4]

Time Complexity:
O(p), where p is the stopping index.

Space Complexity:
O(1)

Important:
This is a learning simulation using a vector.
In an actual unbounded-array problem, the size is unknown.
This program only finds the range; it does not perform Binary Search.
*/
