
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

/*
Problem:
Car Pooling - LeetCode 1094

Pattern:
Line Sweep + Difference Array + Prefix Sum

Problem Understanding:

Each trip contains:
[passengers, pickupLocation, dropLocation]

Passengers enter at pickupLocation
and leave at dropLocation.

At no point can passengers inside the car
exceed the given capacity.

Approaches:

1. Brute Force Simulation
2. Difference Array + Prefix Sum
3. Ordered Map + Line Sweep
4. Sorted Events + Line Sweep

Core Observation:

Passenger count changes only at pickup and drop locations.

Pickup:
Add passengers.

Drop:
Subtract passengers.

We need to track the running passenger count
and check whether it exceeds capacity.
*/

/*
Approach 1:
Brute Force Simulation

Time Complexity:
O(1001 * n)

Auxiliary Space:
O(1)
*/

bool carPoolingBrute(vector<vector<int>> &trips, int capacity)
{
    for (int location = 0; location <= 1000; location++)
    {
        int passengers = 0;

        for (const auto &trip : trips)
        {
            int people = trip[0];
            int pickup = trip[1];
            int drop = trip[2];

            if (pickup <= location && location < drop)
            {
                passengers += people;
            }
        }

        if (passengers > capacity)
        {
            return false;
        }
    }

    return true;
}

/*
Approach 2:
Difference Array + Prefix Sum

Time Complexity:
O(n + 1001)

Auxiliary Space:
O(1001)

Main Approach
*/

bool carPoolingDifferenceArray(
    vector<vector<int>> &trips,
    int capacity)
{
    vector<int> diff(1001, 0);

    for (const auto &trip : trips)
    {
        int passengers = trip[0];
        int pickup = trip[1];
        int drop = trip[2];

        diff[pickup] += passengers;
        diff[drop] -= passengers;
    }

    int currentPassengers = 0;

    for (int location = 0; location <= 1000; location++)
    {
        currentPassengers += diff[location];

        if (currentPassengers > capacity)
        {
            return false;
        }
    }

    return true;
}

/*
Approach 3:
Ordered Map + Line Sweep

Time Complexity:
O(n log n)

Auxiliary Space:
O(n)
*/

bool carPoolingMap(vector<vector<int>> &trips, int capacity)
{
    map<int, int> changes;

    for (const auto &trip : trips)
    {
        int passengers = trip[0];
        int pickup = trip[1];
        int drop = trip[2];

        changes[pickup] += passengers;
        changes[drop] -= passengers;
    }

    int currentPassengers = 0;

    for (const auto &[location, change] : changes)
    {
        currentPassengers += change;

        if (currentPassengers > capacity)
        {
            return false;
        }
    }

    return true;
}

/*
Approach 4:
Sorted Events + Line Sweep

Time Complexity:
O(n log n)

Auxiliary Space:
O(n)
*/

bool carPoolingEvents(vector<vector<int>> &trips, int capacity)
{
    vector<pair<int, int>> events;

    for (const auto &trip : trips)
    {
        int passengers = trip[0];
        int pickup = trip[1];
        int drop = trip[2];

        events.push_back({pickup, passengers});
        events.push_back({drop, -passengers});
    }

    sort(events.begin(), events.end());

    int currentPassengers = 0;

    for (const auto &[location, change] : events)
    {
        currentPassengers += change;

        if (currentPassengers > capacity)
        {
            return false;
        }
    }

    return true;
}

/*
Example:

Input:

trips = [
    [2,1,5],
    [3,3,7]
]

capacity = 4

Output:
false


Dry Run:

Trip 1: [2,1,5]
2 passengers enter at location 1.
2 passengers leave at location 5.

Trip 2: [3,3,7]
3 passengers enter at location 3.
3 passengers leave at location 7.


Difference Array:

Initially:
diff = [0, 0, 0, 0, 0, 0, 0, 0]

At location 1:
diff[1] += 2

At location 5:
diff[5] -= 2

At location 3:
diff[3] += 3

At location 7:
diff[7] -= 3


Relevant Changes:

Location 1 -> +2
Location 3 -> +3
Location 5 -> -2
Location 7 -> -3


Prefix Sum:

Location 1:
Passengers = 2

Location 2:
Passengers = 2

Location 3:
Passengers = 5

Location 4:
Passengers = 5

Location 5:
Passengers = 3

Location 6:
Passengers = 3

Location 7:
Passengers = 0


At location 3:

Current passengers = 5
Capacity = 4

5 > 4

Therefore:
Answer = false


Important Concept: Why pickup <= location < drop?

A passenger is inside the car from pickup
until immediately before drop.

For example:

Trip = [2,1,5]

Passenger count:
Locations 1, 2, 3, 4 -> inside
Location 5 -> already dropped off

This is called a half-open interval:
[pickup, drop)


Why Drop Before Pickup at the Same Location?

Consider:

Trip A = [2,1,5]
Trip B = [3,5,7]

At location 5:
2 passengers leave.
3 passengers enter.

The passenger count becomes 3, not 5.

In the sorted events approach, pair sorting
automatically processes -2 before +3
because negative values come before positive values.

In Difference Array and Map approaches,
both changes are combined at the same location.

Therefore, all four approaches handle this correctly.


Pattern Recognition:

Use Difference Array when:

1. Values change at specific indices.
2. Multiple range updates are required.
3. Prefix sum can reconstruct actual values.
4. The coordinate range is reasonably small.

Use Ordered Map or Sorted Events when:

1. Coordinates are sparse or very large.
2. Only event locations matter.
3. You need to process events in sorted order.

Use Brute Force when:

1. Input constraints are small.
2. You need a straightforward reference solution.


Complexity Comparison:

Let n = number of trips.

Approach 1:
O(1001 * n) time
O(1) auxiliary space

Approach 2:
O(n + 1001) time
O(1001) auxiliary space

Approach 3:
O(n log n) time
O(n) auxiliary space

Approach 4:
O(n log n) time
O(n) auxiliary space


Common Mistakes:

1. Using pickup <= location <= drop.
   Drop location must be excluded.

2. Forgetting to subtract passengers at drop.

3. Checking only pickup locations without
   accounting for passengers already inside.

4. Processing pickup before drop at the same
   location in an event-based implementation.

5. Confusing Difference Array with Prefix Sum.

6. Assuming every coordinate must be stored
   when coordinates can be sparse.


Revision Notes:

Difference Array:
diff[pickup] += passengers
diff[drop] -= passengers

Prefix Sum:
currentPassengers += diff[location]

Capacity Check:
currentPassengers > capacity

Line Sweep:
Process events in increasing location order.

Core Formula:
Passenger Count at Location =
Sum of all changes up to that location.
*/

int main()
{
    vector<vector<int>> trips =
        {
            {2, 1, 5},
            {3, 3, 7}};

    int capacity = 4;

    bool answer1 = carPoolingBrute(trips, capacity);
    bool answer2 = carPoolingDifferenceArray(trips, capacity);
    bool answer3 = carPoolingMap(trips, capacity);
    bool answer4 = carPoolingEvents(trips, capacity);

    cout << "Brute Force      : "
         << (answer1 ? "true" : "false") << '\n';

    cout << "Difference Array : "
         << (answer2 ? "true" : "false") << '\n';

    cout << "Ordered Map      : "
         << (answer3 ? "true" : "false") << '\n';

    cout << "Sorted Events    : "
         << (answer4 ? "true" : "false") << '\n';

    return 0;
}
