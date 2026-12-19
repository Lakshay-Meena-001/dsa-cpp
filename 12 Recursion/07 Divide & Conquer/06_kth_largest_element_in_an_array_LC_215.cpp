
/*
    Question:
    Kth Largest Element in an Array

    LeetCode: 215

    Given an integer array and k,
    return the kth largest element.

    Example:

    Input:
    nums = {3, 2, 1, 5, 6, 4}
    k = 2

    Output:
    5

    Pattern:
    Divide and Conquer
    Quickselect
*/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    // Partition using Lomuto partition scheme
    int partition(vector<int> &nums, int low, int high)
    {
        // Choose last element as pivot
        int pivot = nums[high];

        // Boundary of elements <= pivot
        int i = low - 1;

        // Traverse elements before the pivot
        for (int j = low; j < high; j++)
        {
            if (nums[j] <= pivot)
            {
                i++;

                swap(nums[i], nums[j]);
            }
        }

        // Place pivot at its correct position
        swap(nums[i + 1], nums[high]);

        return i + 1;
    }

    // Recursive Quickselect
    int quickSelect(vector<int> &nums, int low, int high, int targetIndex)
    {
        // Base Case:
        // Only one element remains
        if (low == high)
        {
            return nums[low];
        }

        // Partition current search range
        int pivotIndex = partition(nums, low, high);

        // Base Case:
        // Pivot is at the required sorted index
        if (pivotIndex == targetIndex)
        {
            return nums[pivotIndex];
        }

        // Recursive Call 1:
        // Required element is in the right partition
        else if (pivotIndex < targetIndex)
        {
            return quickSelect(nums, pivotIndex + 1, high, targetIndex);
        }

        // Recursive Call 2:
        // Required element is in the left partition
        else
        {
            return quickSelect(nums, low, pivotIndex - 1, targetIndex);
        }
    }

public:
    int findKthLargest(vector<int> &nums, int k)
    {
        int n = nums.size();

        // Convert kth largest into ascending index
        int targetIndex = n - k;

        return quickSelect(nums, 0, n - 1, targetIndex);
    }
};

int main()
{
    Solution obj;

    vector<int> nums = {3, 2, 1, 5, 6, 4};

    int k = 2;

    int answer = obj.findKthLargest(nums, k);

    cout << "K = " << k << "\n";

    cout << "Kth Largest Element: "
         << answer << "\n";

    return 0;
}

/*
    THEORY BLOCK

    1. Pattern:
       Divide and Conquer + Quickselect.

    2. State Design:
       quickSelect(nums, low, high, targetIndex).

    3. Partition:
       Uses Lomuto partition scheme.
       Pivot is placed at its final sorted index.

    4. Target Index:
       For kth largest in ascending order:

       targetIndex = n - k.

    5. Base Cases:

       A. low == high:
          Only one element remains.

       B. pivotIndex == targetIndex:
          Required element found.

    6. Recursive Calls:

       If pivotIndex < targetIndex:
          Search right partition.

       If pivotIndex > targetIndex:
          Search left partition.

    7. Return Propagation:
       Directly return the recursive result.
       Only one partition is processed.

    8. Average Time Complexity:
       O(n).

    9. Worst Time Complexity:
       O(n^2).

       Poor pivot choices can repeatedly produce
       highly unbalanced partitions.

    10. Auxiliary Space:
        Average recursion stack: O(log n).
        Worst recursion stack: O(n).

    11. Important Observations:
        - Complete sorting is not required.
        - Duplicate elements count separately.
        - Target index is n - k.
        - Partition does not sort each partition.
        - Only one side is recursively searched.
        - This implementation modifies the input array.
*/
