
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem:
40_Non_Overlapping_Intervals_LC_435.cpp

Pattern:
Greedy + Sorting by End Time

Approach:
1. Sort intervals by ending point in ascending order.
2. Keep the interval that finishes earliest.
3. Compare the next interval with the last kept interval.
4. If they overlap, remove the current interval.
5. Otherwise, keep it and update lastEnd.
6. Return the total number of removed intervals.

Core Idea:
Choosing the interval that finishes earliest
leaves maximum space for upcoming intervals.

Time Complexity:
O(n log n)

Auxiliary Space:
O(1), excluding sorting implementation overhead.

Learning:
1. Greedy Interval Scheduling
2. Sorting by End Time
3. Overlap Detection
4. Minimum Removal Strategy
*/

int eraseOverlapIntervals(vector<vector<int>> &intervals)
{
    if (intervals.empty())
    {
        return 0;
    }

    sort(intervals.begin(), intervals.end(),
         [](const vector<int> &a, const vector<int> &b)
         {
             return a[1] < b[1];
         });

    int removed = 0;
    int lastEnd = intervals[0][1];

    for (int i = 1; i < intervals.size(); i++)
    {
        int start = intervals[i][0];
        int end = intervals[i][1];

        if (start < lastEnd)
        {
            removed++;
        }
        else
        {
            lastEnd = end;
        }
    }

    return removed;
}

/*
Example:

Input:

intervals = [[1,2], [2,3], [3,4], [1,3]]

Output:
1

Explanation:

Remove [1,3].

Remaining intervals:
[1,2], [2,3], [3,4]

These intervals do not overlap.


Dry Run:

Step 1: Sort by Ending Point

Original:
[[1,2], [2,3], [3,4], [1,3]]

Sorted:
[[1,2], [2,3], [1,3], [3,4]]

Step 2: Initialize

removed = 0
lastEnd = 2

Step 3: Process [2,3]

start = 2
end = 3

2 < 2 is false.

No overlap.

Keep [2,3].

lastEnd = 3

Step 4: Process [1,3]

start = 1
end = 3

1 < 3 is true.

Overlap found.

Remove [1,3].

removed = 1

lastEnd remains 3.

Step 5: Process [3,4]

start = 3
end = 4

3 < 3 is false.

No overlap.

Keep [3,4].

lastEnd = 4

Final:

removed = 1

Answer = 1


Pattern Recognition:

Use this approach when:
1. Maximum non-overlapping intervals are required.
2. Minimum intervals must be removed.
3. We need to select compatible intervals.

Fast Recall:

Sort by END ascending.

If:
current.start < lastEnd

Remove current interval.

Otherwise:
Keep current interval.
Update lastEnd = current.end.


Complexity Analysis:

Sorting:
O(n log n)

Traversal:
O(n)

Total Time:
O(n log n)

Auxiliary Space:
O(1) for the greedy traversal.

Sorting may require additional implementation-dependent
temporary memory.


Edge Cases:

1. Empty intervals.
2. Single interval.
3. No overlapping intervals.
4. All intervals overlap.
5. Intervals touching at endpoints.
6. Same ending points.
7. Nested intervals.


Common Mistakes:

1. Sorting by starting point instead of ending point.
2. Using <= instead of < for overlap detection.
3. Updating lastEnd after removing an interval.
4. Choosing the interval that starts earliest
   instead of the one that ends earliest.
5. Forgetting the empty input case.


Revision Notes:

1. Sort intervals by ending point.
2. Select the first interval.
3. Track its ending point using lastEnd.
4. Remove overlapping intervals.
5. Keep non-overlapping intervals.
6. Count removed intervals.

Important:
When intervals touch at endpoints,
they are considered non-overlapping.

For example:
[1,2] and [2,3] can both be kept.
*/

int main()
{
    vector<vector<int>> intervals =
        {
            {1, 2},
            {2, 3},
            {3, 4},
            {1, 3}};

    cout << eraseOverlapIntervals(intervals) << '\n';

    return 0;
}
