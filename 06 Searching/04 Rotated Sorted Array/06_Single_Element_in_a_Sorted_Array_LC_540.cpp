
#include <iostream>
#include <vector>
using namespace std;

int singleNonDuplicate(vector<int> &nums)
{
    int low = 0;
    int high = nums.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        // Make mid even so mid and mid+1 form a pair.
        if (mid % 2 == 1)
        {
            mid--;
        }

        if (nums[mid] == nums[mid + 1])
        {
            // Pair is correct, so single element is on the right.
            low = mid + 2;
        }
        else
        {
            // Pair is broken, so single element is here or on the left.
            high = mid;
        }
    }

    return nums[low];
}

int main()
{
    vector<int> nums = {1, 1, 2, 3, 3, 4, 4, 8, 8};

    cout << "Single element: "
         << singleNonDuplicate(nums) << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Index Parity (Pair Position Pattern).

Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Calculate mid.
3. If mid is odd, decrement it to make it even.
4. Compare nums[mid] with nums[mid + 1].
5. If equal, single element lies on the right:
   low = mid + 2.
6. Otherwise, single element lies at mid or on the left:
   high = mid.
7. When low == high, return nums[low].

Dry Run:
nums = [1, 1, 2, 3, 3, 4, 4, 8, 8]

Initial: low = 0, high = 8

Iteration 1:
mid = 4
mid is even.
nums[4] = 3, nums[5] = 4
Not equal.
high = 4

Iteration 2:
mid = 2
mid is even.
nums[2] = 2, nums[3] = 3
Not equal.
high = 2

Iteration 3:
mid = 1
mid is odd, so mid = 0.
nums[0] = 1, nums[1] = 1
Equal.
low = 2

Now low = 2, high = 2.
Return nums[2] = 2.

Output: 2

Time Complexity: O(log n)
Space Complexity: O(1)
*/
