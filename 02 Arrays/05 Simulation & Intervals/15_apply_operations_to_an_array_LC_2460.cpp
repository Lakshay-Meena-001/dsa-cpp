
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem:
Apply Operations to an Array - LeetCode 2460

Pattern:
Array Simulation + Two Pointers

Approach:

Phase 1: Apply Operations

1. Traverse from index 0 to n-2.
2. If nums[i] == nums[i+1]:
   a. Double nums[i].
   b. Set nums[i+1] = 0.
3. Continue left to right.

Phase 2: Move Zeroes

1. Maintain insertPosition = 0.
2. Traverse the array using current pointer.
3. If current element is non-zero:
   a. Swap it with nums[insertPosition].
   b. Increment insertPosition.
4. All zeroes automatically move to the end.

Core Idea:

First modify the array according to the given rules.
Then perform stable in-place compaction of non-zero elements.

Time Complexity:
O(n)

Auxiliary Space:
O(1)

Learning:
1. Array Simulation
2. Two Pointers
3. In-place Modification
4. Stable Compaction
*/

vector<int> applyOperations(vector<int> &nums)
{
    int n = nums.size();

    for (int i = 0; i < n - 1; i++)
    {
        if (nums[i] == nums[i + 1])
        {
            nums[i] *= 2;
            nums[i + 1] = 0;
        }
    }

    int insertPosition = 0;

    for (int current = 0; current < n; current++)
    {
        if (nums[current] != 0)
        {
            swap(nums[insertPosition], nums[current]);
            insertPosition++;
        }
    }

    return nums;
}

/*
Example:

Input:
nums = [1,2,2,1,1,0]


Phase 1: Apply Operations

Initial:
[1,2,2,1,1,0]

i = 0:
1 != 2
No change.

[1,2,2,1,1,0]

i = 1:
2 == 2

nums[1] = 4
nums[2] = 0

[1,4,0,1,1,0]

i = 2:
0 != 1
No change.

i = 3:
1 == 1

nums[3] = 2
nums[4] = 0

[1,4,0,2,0,0]

i = 4:
0 != 0 is false?
Actually, nums[4] == nums[5] == 0.

nums[4] = 0
nums[5] = 0

Array remains:

[1,4,0,2,0,0]


Phase 2: Move Zeroes

Initial:
[1,4,0,2,0,0]

insertPosition = 0

current = 0:
Element = 1
Swap index 0 with index 0.

[1,4,0,2,0,0]

insertPosition = 1

current = 1:
Element = 4
Swap index 1 with index 1.

[1,4,0,2,0,0]

insertPosition = 2

current = 2:
Element = 0
Skip.

current = 3:
Element = 2
Swap index 2 with index 3.

[1,4,2,0,0,0]

insertPosition = 3

current = 4:
Element = 0
Skip.

current = 5:
Element = 0
Skip.


Final Output:

[1,4,2,0,0,0]


Why Does the First Phase Move Left to Right?

The problem explicitly requires operations
from left to right.

Once an adjacent pair is processed,
the next iteration starts at the next index.

Do not restart the traversal after merging.


Why Does the Second Phase Use Two Pointers?

current:
Scans every element.

insertPosition:
Tracks the next position where a non-zero
element should be placed.

This preserves the relative order of non-zero elements.


Complexity Analysis:

Phase 1:
O(n)

Phase 2:
O(n)

Total Time:
O(n)

Auxiliary Space:
O(1)

The array is modified in place.


Edge Cases:

1. Empty array.
2. Single element.
3. All elements are zero.
4. No adjacent equal elements.
5. All elements are equal.
6. Zeroes appear between non-zero elements.
7. Adjacent zeroes are also processed.


Common Mistakes:

1. Skipping an index after merging.
   The next iteration must still follow the
   problem's left-to-right traversal.

2. Moving zeroes before applying operations.
   The required order is operation first,
   zero movement second.

3. Using an extra array unnecessarily.

4. Using unstable rearrangement that changes
   the relative order of non-zero elements.


Revision Notes:

Phase 1:
Adjacent equal -> Double current -> Zero next.

Phase 2:
Non-zero -> Move to insertPosition.

Pattern:
Simulation + Stable In-place Compaction.

Important:
Both phases take O(n) time.
*/

int main()
{
    int n;
    cin >> n;

    vector<int> nums(n);

    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }

    vector<int> ans = applyOperations(nums);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << '\n';

    return 0;
}
