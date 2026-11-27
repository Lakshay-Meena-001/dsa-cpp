
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem:
38_Insert_Interval_LC_57.cpp

Pattern:
Intervals + Greedy + Merging

Approach:
1. Add all intervals that end before newInterval starts.
2. Merge all overlapping intervals with newInterval.
3. Add the merged interval to the result.
4. Add all remaining intervals.

Core Idea:
Since intervals are already sorted and non-overlapping,
we can insert and merge the new interval in one traversal.

Time Complexity:
O(n)

Auxiliary Space:
O(n), for the result vector.

Learning:
1. Interval Insertion
2. Overlap Detection
3. Greedy Merging
4. Three-Phase Traversal
*/

vector<vector<int>> insert(
    const vector<vector<int>> &intervals,
    const vector<int> &newInterval)
{
    vector<vector<int>> result;

    int start = newInterval[0];
    int end = newInterval[1];

    int n = intervals.size();
    int i = 0;

    while (i < n && intervals[i][1] < start)
    {
        result.push_back(intervals[i]);
        i++;
    }

    while (i < n && intervals[i][0] <= end)
    {
        start = min(start, intervals[i][0]);
        end = max(end, intervals[i][1]);
        i++;
    }

    result.push_back({start, end});

    while (i < n)
    {
        result.push_back(intervals[i]);
        i++;
    }

    return result;
}

/*
Example:

Input:

intervals = [[1,2], [3,5], [6,7], [8,10], [12,16]]

newInterval = [4,8]

Output:

[[1,2], [3,10], [12,16]]


Dry Run:

Initial:

start = 4
end = 8
result = []

Phase 1: Add Non-Overlapping Intervals Before New Interval

Interval [1,2]:

2 < 4

No overlap.
Add [1,2].

result = [[1,2]]

Phase 2: Merge Overlapping Intervals

Interval [3,5]:

3 <= 8

Overlap found.

start = min(4,3) = 3
end = max(8,5) = 8

Interval [6,7]:

6 <= 8

Overlap found.

start = min(3,6) = 3
end = max(8,7) = 8

Interval [8,10]:

8 <= 8

Overlap found.

start = min(3,8) = 3
end = max(8,10) = 10

Interval [12,16]:

12 > 10

No overlap.
Stop merging.

Add merged interval:

result = [[1,2], [3,10]]

Phase 3: Add Remaining Intervals

Add [12,16].

Final Result:

[[1,2], [3,10], [12,16]]


Pattern Recognition:

Use this approach when:
1. Existing intervals are already sorted.
2. Existing intervals do not overlap.
3. A new interval must be inserted.
4. Overlapping intervals must be merged.

Fast Recall:

Phase 1:
Existing end < new start
Add existing interval.

Phase 2:
Existing start <= new end
Merge intervals.

Phase 3:
Add merged interval.
Add all remaining intervals.


Complexity Analysis:

Every existing interval is visited at most once.

Time Complexity:
O(n)

Auxiliary Space:
O(1), excluding output.

Output Space:
O(n), for the result vector.


Edge Cases:

1. Empty intervals.
2. New interval before all existing intervals.
3. New interval after all existing intervals.
4. New interval overlaps one interval.
5. New interval overlaps multiple intervals.
6. New interval completely contains existing intervals.
7. New interval touches an existing interval boundary.
8. New interval overlaps every existing interval.


Common Mistakes:

1. Forgetting to add intervals before the new interval.
2. Forgetting to merge multiple overlapping intervals.
3. Using incorrect overlap conditions.
4. Forgetting to add the merged interval.
5. Forgetting to append remaining intervals.
6. Sorting unnecessarily when input is already sorted.


Revision Notes:

1. First add intervals lying completely before newInterval.
2. Then merge all overlapping intervals.
3. Add the final merged interval.
4. Append all remaining intervals.
5. Return the result.

Important:
The input is already sorted and non-overlapping.
Therefore, sorting is not required.
*/

int main()
{
    vector<vector<int>> intervals =
        {
            {1, 2},
            {3, 5},
            {6, 7},
            {8, 10},
            {12, 16}};

    vector<int> newInterval = {4, 8};

    vector<vector<int>> result = insert(intervals, newInterval);

    for (const auto &interval : result)
    {
        cout << "[" << interval[0]
             << "," << interval[1]
             << "] ";
    }

    cout << '\n';

    return 0;
}
