
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

/*
Problem:
39_Remove_Covered_Intervals_LC_1288.cpp

Pattern:
Sorting + Greedy

Approach:
1. Sort intervals by starting point in ascending order.
2. If starting points are equal, sort ending points
   in descending order.
3. Maintain the maximum ending point seen so far.
4. If current ending point is smaller than or equal
   to maxEnd, the current interval is covered.
5. Otherwise, count the current interval and update maxEnd.

Core Idea:
After sorting, an interval is covered if its ending
point does not exceed the maximum ending point
of previously processed intervals.

Time Complexity:
O(n log n)

Auxiliary Space:
O(1), excluding sorting implementation overhead.

Learning:
1. Custom Sorting
2. Interval Coverage
3. Greedy Traversal
4. Maximum Tracking
*/

bool compare(const vector<int> &a, const vector<int> &b)
{
    if (a[0] == b[0])
    {
        return a[1] > b[1];
    }

    return a[0] < b[0];
}

int removeCoveredIntervals(vector<vector<int>> &intervals)
{
    sort(intervals.begin(), intervals.end(), compare);

    int count = 0;
    int maxEnd = INT_MIN;

    for (const auto &interval : intervals)
    {
        int end = interval[1];

        if (end <= maxEnd)
        {
            continue;
        }

        count++;

        maxEnd = end;
    }

    return count;
}

/*
Example:

Input:

intervals = [[1,2], [1,3], [1,4]]

Output:
1

Explanation:

[1,2] is covered by [1,4].
[1,3] is covered by [1,4].

Only [1,4] remains.


Dry Run:

Step 1: Custom Sorting

Original:
[[1,2], [1,3], [1,4]]

Sorted:
[[1,4], [1,3], [1,2]]

Reason:
Same starting point, so larger ending point
comes first.

Step 2: Initialize

count = 0
maxEnd = INT_MIN

Step 3: Process [1,4]

end = 4

4 > INT_MIN

Not covered.

count = 1
maxEnd = 4

Step 4: Process [1,3]

end = 3

3 <= 4

Covered by a previously processed interval.

Skip.

Step 5: Process [1,2]

end = 2

2 <= 4

Covered by a previously processed interval.

Skip.

Final:

count = 1

Answer = 1


Pattern Recognition:

An interval [a,b] is covered by [c,d] when:

c <= a AND b <= d

Use this approach when:
1. Intervals need coverage detection.
2. Sorting can establish a useful processing order.
3. We need to track the farthest ending point.

Fast Recall:

Sort:
Start ascending.
End descending when starts are equal.

Maintain:
maxEnd

If:
currentEnd <= maxEnd

Then:
Current interval is covered.

Otherwise:
count++
maxEnd = currentEnd


Complexity Analysis:

Sorting:
O(n log n)

Traversal:
O(n)

Total Time:
O(n log n)

Auxiliary Space:
O(1) for the greedy traversal.

Sorting may require O(log n) implementation-dependent
stack space.


Edge Cases:

1. Empty intervals.
2. Only one interval.
3. All intervals are covered.
4. No intervals are covered.
5. Same starting points.
6. Same ending points.
7. Completely nested intervals.
8. Non-overlapping intervals.


Common Mistakes:

1. Sorting equal starting points by ascending ending point.
2. Checking only the immediately previous interval.
3. Forgetting to maintain the maximum ending point.
4. Counting covered intervals.
5. Updating maxEnd even when the current interval is covered.


Revision Notes:

1. Sort by starting point ascending.
2. For equal starts, sort ending point descending.
3. Maintain maxEnd.
4. If current end <= maxEnd, skip the interval.
5. Otherwise, count it and update maxEnd.

Important:
We track the maximum ending point rather than
just the previous interval's ending point because
an earlier interval may cover multiple later intervals.
*/

int main()
{
    vector<vector<int>> intervals =
        {
            {1, 2},
            {1, 3},
            {1, 4}};

    cout << removeCoveredIntervals(intervals) << '\n';

    return 0;
}
