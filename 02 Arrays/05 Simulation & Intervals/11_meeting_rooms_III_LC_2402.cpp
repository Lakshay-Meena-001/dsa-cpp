
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

/*
Problem:
Meeting Rooms III - LeetCode 2402

Pattern:
Greedy + Two Min Heaps

Approach:

1. Sort meetings by their original start time.
2. Maintain two min-heaps:
   a. Available rooms: smallest room number first.
   b. Busy rooms: earliest ending time first.
3. Before processing a meeting, release every room
   whose ending time is <= the meeting's start time.
4. If an available room exists:
   Assign the smallest numbered room.
5. Otherwise:
   Delay the meeting until the earliest room becomes free.
6. Preserve the original meeting duration.
7. Count meetings assigned to each room.
8. Return the room with the maximum meeting count.
   In case of a tie, return the smallest room number.

Core Idea:

Always assign the smallest available room.
If no room is available, choose the room that
becomes free earliest.

Time Complexity:
O(m log m + m log n)

m = number of meetings
n = number of rooms

Auxiliary Space:
O(n + m) including the meeting sort and heaps.

Learning:
1. Min Heap
2. Greedy Scheduling
3. Multiple Priority Queues
4. Meeting Delay
5. Tie Breaking
*/

int mostBooked(int n, vector<vector<int>> &meetings)
{
    sort(meetings.begin(), meetings.end());

    priority_queue<int, vector<int>, greater<int>> availableRooms;

    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>>
        busyRooms;

    for (int room = 0; room < n; room++)
    {
        availableRooms.push(room);
    }

    vector<int> count(n, 0);

    for (const auto &meeting : meetings)
    {
        long long start = meeting[0];
        long long end = meeting[1];

        while (!busyRooms.empty() && busyRooms.top().first <= start)
        {
            int room = busyRooms.top().second;

            busyRooms.pop();

            availableRooms.push(room);
        }

        if (!availableRooms.empty())
        {
            int room = availableRooms.top();

            availableRooms.pop();

            count[room]++;

            busyRooms.push({end, room});
        }
        else
        {
            auto [freeTime, room] = busyRooms.top();

            busyRooms.pop();

            long long duration = end - start;
            long long newEnd = freeTime + duration;

            count[room]++;

            busyRooms.push({newEnd, room});
        }
    }

    int answer = 0;

    for (int room = 1; room < n; room++)
    {
        if (count[room] > count[answer])
        {
            answer = room;
        }
    }

    return answer;
}

/*
Example:

Input:

n = 2

meetings = [
    [0,10],
    [1,5],
    [2,7],
    [3,4]
]

Output:
0


Dry Run:

Initially:

Available Rooms = [0, 1]
Busy Rooms = []
Count = [0, 0]


Meeting 1: [0,10]

Room 0 is available.

Assign meeting to room 0.

Busy Rooms = [(10,0)]
Count = [1,0]


Meeting 2: [1,5]

No room is available.

Room 0 becomes free at time 10.

Duration = 5 - 1 = 4

New End = 10 + 4 = 14

Meeting is delayed to [10,14].

Busy Rooms = [(14,0)]
Count = [2,0]


Meeting 3: [2,7]

No room is available.

Room 0 becomes free at time 14.

Duration = 7 - 2 = 5

New End = 14 + 5 = 19

Meeting is delayed to [14,19].

Busy Rooms = [(19,0)]
Count = [3,0]


Meeting 4: [3,4]

No room is available.

Room 0 becomes free at time 19.

Duration = 4 - 3 = 1

New End = 19 + 1 = 20

Meeting is delayed to [19,20].

Busy Rooms = [(20,0)]
Count = [4,0]


Final:

Room 0 conducted 4 meetings.
Room 1 conducted 0 meetings.

Answer = 0


Why Two Min Heaps?

Heap 1: availableRooms

Stores room numbers.

Example:
[0, 1, 2, 3]

The smallest room number is always selected.

Heap 2: busyRooms

Stores:
{endTime, roomNumber}

Example:
{10, 2}, {8, 1}, {12, 0}

The smallest pair comes first.

First priority:
Earliest ending time.

Second priority:
Smallest room number.

This automatically handles equal ending times.


Pattern Recognition:

Use two heaps when a scheduling problem requires:

1. Selecting the smallest available resource.
2. Tracking when occupied resources become free.
3. Releasing resources as time progresses.
4. Delaying tasks when all resources are occupied.

Fast Recall:

Sort meetings by start time.

Before assignment:
Release all rooms with endTime <= start.

If an available room exists:
Choose the smallest room number.

Otherwise:
Choose the earliest finishing room.
Preserve duration.
Calculate newEnd = freeTime + duration.


Complexity Analysis:

Sorting meetings:
O(m log m)

Processing meetings:
O(m log n)

Each meeting enters and leaves a heap
a constant number of times.

Total:
O(m log m + m log n)

Space:
O(n) for room heaps and frequency array.
O(m) may be used by sorting implementation.


Edge Cases:

1. Only one room.
2. All meetings overlap.
3. No meetings overlap.
4. Multiple rooms become free simultaneously.
5. Multiple rooms have the same ending time.
6. Meetings have different durations.
7. Several rooms have equal meeting counts.


Common Mistakes:

1. Using int for delayed meeting end times.
   Use long long to prevent overflow.

2. Forgetting to release all rooms that are free.

3. Using < instead of <= when releasing rooms.
   A room ending exactly at the next meeting's
   start time is available.

4. Choosing the smallest room number when all
   rooms are busy.
   In that case, choose the earliest free room.

5. Forgetting to preserve the original duration
   when delaying a meeting.

6. Ignoring tie-breaking rules.

7. Updating the room's end time using the original
   meeting end instead of freeTime + duration.


Revision Notes:

Available Heap:
Smallest room number first.

Busy Heap:
Earliest end time first.
Tie -> smallest room number.

Available room:
Schedule at original start time.

No available room:
Schedule at earliest free time.

Meeting duration:
Original end - original start.

New ending time:
Earliest free time + original duration.

Final answer:
Maximum meeting count.
Tie -> smallest room number.
*/

int main()
{
    int n = 2;

    vector<vector<int>> meetings =
        {
            {0, 10},
            {1, 5},
            {2, 7},
            {3, 4}};

    cout << mostBooked(n, meetings) << '\n';

    return 0;
}
