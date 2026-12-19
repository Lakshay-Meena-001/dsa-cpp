
/*
Question:
Find the smallest positive divisor such that the sum of
the ceiling division of every array element by the divisor
is less than or equal to the given threshold.

Input:
nums = {1, 2, 5, 9}
threshold = 6

Output:
5

Approach:
1. Search space is from 1 to maximum element.
2. Use a feasibility function to check a divisor.
3. Calculate ceiling division for every element.
4. If the total sum is within threshold, divisor is valid.
5. Apply Binary Search to find the first valid divisor.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether a divisor satisfies the threshold.
bool isValidDivisor(vector<int> &nums, int threshold, int divisor)
{
    long long total = 0;

    for (int num : nums)
    {
        total += (num + divisor - 1) / divisor;

        if (total > threshold)
        {
            return false;
        }
    }

    return true;
}

// Finds the smallest valid divisor using Binary Search.
int smallestDivisor(vector<int> &nums, int threshold)
{
    int low = 1;
    int high = *max_element(nums.begin(), nums.end());

    int answer = -1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (isValidDivisor(nums, threshold, mid))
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
    vector<int> nums = {1, 2, 5, 9};
    int threshold = 6;

    cout << "Smallest Divisor: "
         << smallestDivisor(nums, threshold) << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer - Minimize Maximum - First True.

Step-by-Step Algorithm:
1. Initialize low = 1.
2. Initialize high = maximum element of the array.
3. Calculate mid using the safe midpoint formula.
4. Check whether mid is a valid divisor.
5. If valid:
   - Store mid as the current answer.
   - Search for a smaller divisor.
6. If invalid:
   - Search for a larger divisor.
7. Return the smallest valid divisor.

Dry Run:
nums = {1, 2, 5, 9}
threshold = 6

Initial:
low = 1, high = 9, answer = -1

Iteration 1:
mid = 5
Ceiling divisions = {1, 1, 1, 2}
Total = 5
5 <= 6, valid.
answer = 5
high = 4

Iteration 2:
low = 1, high = 4
mid = 2
Ceiling divisions = {1, 1, 3, 5}
Total = 10
10 > 6, invalid.
low = 3

Iteration 3:
low = 3, high = 4
mid = 3
Ceiling divisions = {1, 1, 2, 3}
Total = 7
7 > 6, invalid.
low = 4

Iteration 4:
low = 4, high = 4
mid = 4
Ceiling divisions = {1, 1, 2, 3}
Total = 7
7 > 6, invalid.
low = 5

Now low > high, so Binary Search stops.

Final Answer = 5

Time Complexity:
O(n * log M)
n = number of elements.
M = maximum element in nums.

Space Complexity:
O(1) auxiliary space.

Important:
1. Use ceiling division, not normal integer division.
2. Use long long for the running sum.
3. Search for the first valid divisor.
4. Early return when total exceeds threshold.

Learning:
When increasing a divisor makes the feasibility condition
easier to satisfy, look for a First True using Binary Search.
*/
