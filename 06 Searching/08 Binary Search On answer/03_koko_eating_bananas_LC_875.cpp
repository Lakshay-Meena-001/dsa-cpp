
/*
Question:
Koko has several piles of bananas. She eats at a fixed
speed of k bananas per hour.

Given the banana piles and available hours,
find the minimum integer eating speed required
to finish all bananas within the given hours.

Conditions:
1. Koko can eat from only one pile in one hour.
2. She cannot switch piles during an hour.
3. If a pile has fewer bananas than her speed,
   she finishes that pile and waits for the remaining time.
4. All piles must be finished within h hours.

Input:
piles = {3, 6, 7, 11}
hours = 8

Output:
4

Approach:
Binary Search on Answer + Greedy Feasibility.

1. Minimum possible speed is 1.
2. Maximum possible speed is the largest pile.
3. Apply Binary Search in this speed range.
4. For every mid, check whether Koko can finish
   all piles within the available hours.
5. If feasible, store mid and search for a smaller speed.
6. If not feasible, search for a larger speed.
7. Return the minimum feasible speed.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether Koko can finish all piles
// within the given hours at the specified speed.
bool canFinish(vector<int>& piles, int hours, long long speed)
{
    long long requiredHours = 0;

    for (int bananas : piles)
    {
        // Calculate hours required for the current pile.
        requiredHours += (bananas + speed - 1) / speed;

        // Stop if available hours are exceeded.
        if (requiredHours > hours)
        {
            return false;
        }
    }

    return true;
}

// Finds the minimum eating speed required.
long long minimumEatingSpeed(vector<int>& piles, int hours)
{
    if (piles.empty() || hours < (int)piles.size())
    {
        return -1;
    }

    long long low = 1;
    long long high = *max_element(piles.begin(), piles.end());

    long long answer = high;

    // Binary Search on the answer space.
    while (low <= high)
    {
        long long mid = low + (high - low) / 2;

        if (canFinish(piles, hours, mid))
        {
            // Current speed is feasible.
            answer = mid;

            // Try to find a smaller feasible speed.
            high = mid - 1;
        }
        else
        {
            // Current speed is insufficient.
            // Search for a larger speed.
            low = mid + 1;
        }
    }

    return answer;
}

int main()
{
    vector<int> piles = {3, 6, 7, 11};
    int hours = 8;

    long long answer = minimumEatingSpeed(piles, hours);

    cout << "Minimum Eating Speed: " << answer << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer + Greedy Feasibility Checking.
First True Binary Search.

Step-by-Step Algorithm:

1. Initialize:
   low = 1
   high = maximum pile size.

2. Calculate mid:
   mid = low + (high - low) / 2.

3. Call canFinish() to check whether
   the given speed is feasible.

4. If canFinish() returns true:
   - Store mid as answer.
   - Search left for a smaller speed.
   - high = mid - 1.

5. If canFinish() returns false:
   - Current speed is insufficient.
   - Search right for a larger speed.
   - low = mid + 1.

6. When low > high, return answer.

Dry Run:

Input:
piles = {3, 6, 7, 11}
hours = 8

Initial:
low = 1
high = 11

Iteration 1:
mid = 6

Required hours:
Pile 3  = 1
Pile 6  = 1
Pile 7  = 2
Pile 11 = 2

Total = 6

6 <= 8, feasible.

answer = 6
high = 5

Iteration 2:
low = 1
high = 5
mid = 3

Required hours:
Pile 3  = 1
Pile 6  = 2
Pile 7  = 3
Pile 11 = 4

Total = 10

10 > 8, not feasible.

low = 4

Iteration 3:
low = 4
high = 5
mid = 4

Required hours:
Pile 3  = 1
Pile 6  = 2
Pile 7  = 2
Pile 11 = 3

Total = 8

8 <= 8, feasible.

answer = 4
high = 3

Now:
low = 4
high = 3

Search ends.

Final Answer:
4

Time Complexity:

Let:
n = number of piles
M = maximum pile size

1. Finding maximum pile: O(n)
2. Binary Search iterations: O(log M)
3. Each feasibility check: O(n)

Overall Time Complexity:
O(n * log M)

Space Complexity:
O(1) auxiliary space.

Important:

1. Minimum speed is 1, not the minimum pile size.
2. Maximum speed is the largest pile.
3. Each pile requires ceiling division.
4. We use long long for requiredHours and speed.
5. Feasibility follows:
   F F F T T T ...
6. This is First True Binary Search.
7. When speed increases, required hours cannot increase.
8. If hours < number of piles, finishing is impossible
   because every pile needs at least one hour.

Learning:

Program 03:
Checks whether a given eating speed is feasible.

This program:
Uses the same feasibility checker with Binary Search
to find the minimum feasible eating speed.

Core Insight:
When a smaller answer is required and feasibility
changes from False to True, search for First True.
*/
