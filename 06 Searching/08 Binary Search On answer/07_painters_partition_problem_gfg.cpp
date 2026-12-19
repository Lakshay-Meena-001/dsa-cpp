
/*
Question:
Given an array representing board lengths and k painters,
allocate contiguous boards to painters such that the
maximum painting time is minimized.

Each painter paints one unit of board length in one unit of time.

Input:
boards = {10, 20, 30, 40}
k = 2

Output:
60

Approach:
1. Search space ranges from maximum board length to total length.
2. Use greedy feasibility checking for a given time limit.
3. If allocation is possible, search for a smaller time.
4. Otherwise, search for a larger time.
5. Return the minimum feasible maximum painting time.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether all boards can be painted within maxTime.
bool canPaint(vector<int>& boards, int painters, long long maxTime)
{
    int requiredPainters = 1;
    long long currentTime = 0;

    for (int length : boards)
    {
        // A single board cannot exceed the time limit.
        if (length > maxTime)
        {
            return false;
        }

        if (currentTime + length <= maxTime)
        {
            currentTime += length;
        }
        else
        {
            requiredPainters++;
            currentTime = length;
        }

        // More painters are required than available.
        if (requiredPainters > painters)
        {
            return false;
        }
    }

    return true;
}

// Finds the minimum possible painting time.
long long painterPartition(vector<int>& boards, int painters)
{
    int n = boards.size();

    if (painters <= 0 || painters > n)
    {
        return -1;
    }

    long long low = *max_element(boards.begin(), boards.end());
    long long high = 0;

    for (int length : boards)
    {
        high += length;
    }

    long long answer = -1;

    while (low <= high)
    {
        long long mid = low + (high - low) / 2;

        if (canPaint(boards, painters, mid))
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
    vector<int> boards = {10, 20, 30, 40};
    int painters = 2;

    cout << "Minimum Painting Time: "
         << painterPartition(boards, painters) << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer - Minimize Maximum - First True.

Step-by-Step Algorithm:
1. Check whether painters <= number of boards.
2. Set low to the maximum board length.
3. Set high to the sum of all board lengths.
4. Calculate mid using the safe midpoint formula.
5. Check whether all boards can be painted within mid time.
6. If feasible:
   - Store mid as the current answer.
   - Search the smaller half.
7. If infeasible:
   - Search the larger half.
8. Return the minimum feasible painting time.

Dry Run:
boards = {10, 20, 30, 40}
painters = 2

Initial:
low = 40
high = 100
answer = -1

Iteration 1:
mid = 70

Painter 1: 10 + 20 + 30 = 60
Painter 2: 40

Required painters = 2
Feasible.

answer = 70
high = 69

Iteration 2:
low = 40, high = 69
mid = 54

Painter 1: 10 + 20 = 30
Painter 2: 30
Painter 3: 40

Required painters = 3
Not feasible.

low = 55

Iteration 3:
low = 55, high = 69
mid = 62

Painter 1: 10 + 20 + 30 = 60
Painter 2: 40

Required painters = 2
Feasible.

answer = 62
high = 61

Iteration 4:
low = 55, high = 61
mid = 58

Painter 1: 10 + 20 = 30
Painter 2: 30
Painter 3: 40

Required painters = 3
Not feasible.

low = 59

Iteration 5:
low = 59, high = 61
mid = 60

Painter 1: 10 + 20 + 30 = 60
Painter 2: 40

Required painters = 2
Feasible.

answer = 60
high = 59

Now low > high, so Binary Search stops.

Final Answer = 60

Time Complexity:
O(n * log(S - M + 1))

n = number of boards.
S = sum of all board lengths.
M = maximum board length.

Space Complexity:
O(1) auxiliary space.

Important:
1. Boards must be allocated contiguously.
2. A board cannot be split between painters.
3. Painters work simultaneously.
4. Completion time is the maximum workload of any painter.
5. Use long long for sums and Binary Search bounds.

Learning:
For contiguous partition problems that minimize the
maximum group sum, use greedy feasibility + First True.
*/
