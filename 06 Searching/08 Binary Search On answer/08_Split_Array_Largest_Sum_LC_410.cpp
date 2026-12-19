
/*
Question:
Split an array into exactly k non-empty contiguous subarrays.
Minimize the largest sum among all subarrays.

Input:
nums = {7, 2, 5, 10, 8}
k = 2

Output:
18

Approach:
1. Search space ranges from maximum element to total sum.
2. Use greedy feasibility checking for a given maximum sum.
3. If required subarrays <= k, the limit is feasible.
4. If feasible, search for a smaller maximum sum.
5. Otherwise, search for a larger maximum sum.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether the array can be split within the given sum limit.
bool canSplit(vector<int> &nums, int k, long long maxSum)
{
    int requiredSubarrays = 1;
    long long currentSum = 0;

    for (int num : nums)
    {
        // A single element cannot exceed the allowed limit.
        if (num > maxSum)
        {
            return false;
        }

        if (currentSum + num <= maxSum)
        {
            currentSum += num;
        }
        else
        {
            requiredSubarrays++;
            currentSum = num;
        }

        // More subarrays are required than allowed.
        if (requiredSubarrays > k)
        {
            return false;
        }
    }

    return true;
}

// Finds the minimum possible largest subarray sum.
long long splitArray(vector<int> &nums, int k)
{
    int n = nums.size();

    if (k <= 0 || k > n)
    {
        return -1;
    }

    long long low = *max_element(nums.begin(), nums.end());
    long long high = 0;

    for (int num : nums)
    {
        high += num;
    }

    long long answer = -1;

    while (low <= high)
    {
        long long mid = low + (high - low) / 2;

        if (canSplit(nums, k, mid))
        {
            answer = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return answer;
}

int main()
{
    vector<int> nums = {7, 2, 5, 10, 8};
    int k = 2;

    cout << "Minimum Largest Subarray Sum: " << splitArray(nums, k) << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer - Minimize Maximum - First True.

Step-by-Step Algorithm:
1. Set low to the maximum element.
2. Set high to the sum of all elements.
3. Calculate mid using the safe midpoint formula.
4. Check whether the array can be split within mid.
5. If feasible:
   - Store mid as the current answer.
   - Search the smaller half.
6. If infeasible:
   - Search the larger half.
7. Return the minimum feasible maximum sum.

Dry Run:
nums = {7, 2, 5, 10, 8}
k = 2

Initial:
low = 10
high = 32
answer = -1

Iteration 1:
mid = 21

Subarray 1: {7, 2, 5} = 14
Subarray 2: {10, 8} = 18

Required subarrays = 2
Feasible.

answer = 21
high = 20

Iteration 2:
low = 10, high = 20
mid = 15

Subarray 1: {7, 2, 5} = 14
Subarray 2: {10} = 10
Subarray 3: {8} = 8

Required subarrays = 3
Not feasible.

low = 16

Iteration 3:
low = 16, high = 20
mid = 18

Subarray 1: {7, 2, 5} = 14
Subarray 2: {10, 8} = 18

Required subarrays = 2
Feasible.

answer = 18
high = 17

Iteration 4:
low = 16, high = 17
mid = 16

Subarray 1: {7, 2, 5} = 14
Subarray 2: {10} = 10
Subarray 3: {8} = 8

Required subarrays = 3
Not feasible.

low = 17

Iteration 5:
low = 17, high = 17
mid = 17

Subarray 1: {7, 2, 5} = 14
Subarray 2: {10} = 10
Subarray 3: {8} = 8

Required subarrays = 3
Not feasible.

low = 18

Now low > high, so Binary Search stops.

Final Answer = 18

Time Complexity:
O(n * log(S - M + 1))

n = number of array elements.
S = sum of all elements.
M = maximum element.

Space Complexity:
O(1) auxiliary space.

Important:
1. Subarrays must be contiguous.
2. Exactly k non-empty subarrays are required.
3. Feasibility uses requiredSubarrays <= k.
4. This condition is valid because nums contains positive integers.
5. Use long long for sums and Binary Search bounds.

Learning:
For contiguous partition problems that minimize the
largest group sum, use Greedy + Binary Search on Answer.
*/
