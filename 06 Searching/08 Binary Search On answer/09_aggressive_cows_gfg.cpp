
/*
Question:
Place k cows in n stalls such that the minimum distance
between any two placed cows is maximized.

Input:
stalls = {1, 2, 4, 8, 9}
k = 3

Output:
3

Approach:
1. Sort the stall positions.
2. Search space ranges from 1 to maximum possible distance.
3. Use greedy feasibility checking for a given distance.
4. If placement is possible, search for a larger distance.
5. Otherwise, search for a smaller distance.
6. Return the largest feasible minimum distance.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether all cows can be placed with the given minimum distance.
bool canPlaceCows(vector<int> &stalls, int cows, int minDistance)
{
    int cowsPlaced = 1;
    int lastPosition = stalls[0];

    for (int i = 1; i < stalls.size(); i++)
    {
        if (stalls[i] - lastPosition >= minDistance)
        {
            cowsPlaced++;
            lastPosition = stalls[i];
        }

        if (cowsPlaced >= cows)
        {
            return true;
        }
    }

    return false;
}

// Finds the maximum possible minimum distance.
int aggressiveCows(vector<int> &stalls, int cows)
{
    int n = stalls.size();

    if (cows <= 0 || cows > n)
    {
        return -1;
    }

    sort(stalls.begin(), stalls.end());

    int low = 1;
    int high = stalls[n - 1] - stalls[0];

    int answer = 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (canPlaceCows(stalls, cows, mid))
        {
            answer = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return answer;
}

int main()
{
    vector<int> stalls = {1, 2, 4, 8, 9};
    int cows = 3;

    cout << "Maximum Minimum Distance: "
         << aggressiveCows(stalls, cows) << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer - Maximize Minimum - Last True.

Step-by-Step Algorithm:
1. Sort the stall positions.
2. Set low = 1.
3. Set high = maximum stall position - minimum stall position.
4. Calculate mid using the safe midpoint formula.
5. Check whether all cows can be placed with at least mid distance.
6. If feasible:
   - Store mid as the current answer.
   - Search for a larger distance.
7. If infeasible:
   - Search for a smaller distance.
8. Return the maximum feasible minimum distance.

Dry Run:
stalls = {1, 2, 4, 8, 9}
cows = 3

Initial:
low = 1
high = 8
answer = 0

Iteration 1:
mid = 4

Cow 1 -> Stall 1
Cow 2 -> Stall 8
Stall 9 -> Distance 1, skip.

Only 2 cows placed.
Not feasible.

high = 3

Iteration 2:
low = 1, high = 3
mid = 2

Cow 1 -> Stall 1
Cow 2 -> Stall 4
Cow 3 -> Stall 8

3 cows placed.
Feasible.

answer = 2
low = 3

Iteration 3:
low = 3, high = 3
mid = 3

Cow 1 -> Stall 1
Cow 2 -> Stall 4
Cow 3 -> Stall 8

3 cows placed.
Feasible.

answer = 3
low = 4

Now low > high, so Binary Search stops.

Final Answer = 3

Time Complexity:
O(n log n + n * log D)

n = number of stalls.
D = maximum stall position - minimum stall position.

Sorting: O(n log n)
Binary Search with feasibility check: O(n * log D)

Space Complexity:
O(1) auxiliary space, excluding sorting implementation details.

Important:
1. Sort stalls before greedy placement.
2. Place the first cow at the first stall.
3. Compare each candidate with the last placed cow.
4. If distance is sufficient, place the next cow.
5. Feasible distance means search for a larger distance.
6. Use Last True Binary Search.

Learning:
When a problem asks to maximize the minimum distance,
think about Greedy Feasibility + Binary Search on Answer.
*/
