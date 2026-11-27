
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem:
36_Merge_Intervals_LC_56.cpp

Pattern:
Sorting + Greedy

Approach:
1. Sort intervals by starting point.
2. Initialize current interval with the first interval.
3. Compare current interval with the next interval.
4. If they overlap, merge them.
5. Otherwise, store current interval and move forward.
6. Store the final interval.

Core Idea:
After sorting, overlapping intervals appear together.
We only need to compare the current interval
with the next interval.

Time Complexity:
O(n log n)

Auxiliary Space:
O(n), for the result vector.

Learning:
1. Interval Sorting
2. Overlap Detection
3. Greedy Merging
4. Maintaining Current Interval
*/

vector<vector<int>> merge(vector<vector<int>> &intervals)
{
    if (intervals.empty())
    {
        return {};
    }

    sort(intervals.begin(), intervals.end());

    vector<vector<int>> result;

    vector<int> current = intervals[0];

    for (int i = 1; i < intervals.size(); i++)
    {
        vector<int> next = intervals[i];

        if (next[0] <= current[1])
        {
            current[1] = max(current[1], next[1]);
        }
        else
        {
            result.push_back(current);
            current = next;
        }
    }

    result.push_back(current);

    return result;
}

/*
Example:

Input:

intervals = [[1,3], [2,6], [8,10], [15,18]]

Output:

[[1,6], [8,10], [15,18]]


Dry Run:

Step 1: Sort Intervals

[[1,3], [2,6], [8,10], [15,18]]

Step 2: Initialize

current = [1,3]
result = []

Step 3: Compare [1,3] with [2,6]

next[0] = 2
current[1] = 3

2 <= 3

Intervals overlap.

Merge:

current[1] = max(3,6) = 6

current = [1,6]

Step 4: Compare [1,6] with [8,10]

8 > 6

No overlap.

Store:
result = [[1,6]]

Update:
current = [8,10]

Step 5: Compare [8,10] with [15,18]

15 > 10

No overlap.

Store:
result = [[1,6], [8,10]]

Update:
current = [15,18]

Step 6: Store Final Interval

result = [[1,6], [8,10], [15,18]]

Final Answer:
[[1,6], [8,10], [15,18]]


Pattern Recognition:

Use this pattern when:
1. Intervals need to be merged.
2. Overlapping ranges must be combined.
3. Sorting can arrange intervals by starting point.

Fast Recall:

Sort by start time.

If:
next.start <= current.end

Merge:
current.end = max(current.end, next.end)

Otherwise:
Store current.
Start a new interval.


Complexity Analysis:

Sorting:
O(n log n)

Merging:
O(n)

Total Time:
O(n log n)

Auxiliary Space:
O(n) for the result vector.

Sorting may also require additional implementation-dependent
temporary memory.


Edge Cases:

1. Empty intervals.
2. Only one interval.
3. No overlapping intervals.
4. All intervals overlap.
5. One interval completely contains another.
6. Intervals with equal starting points.
7. Intervals touching at endpoints.


Common Mistakes:

1. Forgetting to sort intervals.
2. Checking next.end instead of next.start.
3. Updating current.end without using max().
4. Forgetting to push the final interval.
5. Using < instead of <= when touching endpoints
   should also count as overlapping.


Revision Notes:

1. Sort intervals by starting point.
2. Keep one current interval.
3. Compare the next interval with current.
4. Merge when next.start <= current.end.
5. Otherwise, store current and start a new one.
6. Push the final current interval.

Important:
Always use max(current.end, next.end)
because the next interval may be completely
inside the current interval.
*/

int main()
{
    vector<vector<int>> intervals =
        {
            {1, 3},
            {2, 6},
            {8, 10},
            {15, 18}};

    vector<vector<int>> result = merge(intervals);

    for (const auto &interval : result)
    {
        cout << "[" << interval[0]
             << "," << interval[1]
             << "] ";
    }

    cout << '\n';

    return 0;
}
