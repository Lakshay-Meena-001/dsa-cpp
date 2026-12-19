
/*
Question:
Given an array of package weights and a number of days,
check whether all packages can be shipped within the given
number of days using a truck of the given capacity.

Conditions:
1. Packages must be shipped in the same order.
2. Each package must be shipped completely.
3. Total weight shipped in one day cannot exceed capacity.

Input:
weights = {1, 2, 3, 4, 5}
days = 3
capacity = 6

Output:
true

Approach:
Greedy Simulation.

1. Start with the first day.
2. Traverse packages from left to right.
3. Add packages to the current day while capacity permits.
4. If adding a package exceeds capacity, start a new day.
5. Count the required days.
6. If required days exceed allowed days, return false.
7. Otherwise, return true.
*/

#include <iostream>
#include <vector>
using namespace std;

// Checks whether packages can be shipped within given days.
bool canShip(vector<int> &weights, int days, long long capacity)
{
    int requiredDays = 1;
    long long currentLoad = 0;

    for (int weight : weights)
    {
        // Start a new day if capacity gets exceeded.
        if (currentLoad + weight > capacity)
        {
            requiredDays++;
            currentLoad = weight;
        }
        else
        {
            currentLoad += weight;
        }

        // Required days cannot exceed allowed days.
        if (requiredDays > days)
        {
            return false;
        }
    }

    return true;
}

int main()
{
    vector<int> weights = {1, 2, 3, 4, 5};

    int days = 3;
    long long capacity = 6;

    bool answer = canShip(weights, days, capacity);

    cout << boolalpha << answer;

    return 0;
}

/*
Pattern Used:
Greedy Simulation + Feasibility Checking.

Step-by-Step Algorithm:
1. Initialize requiredDays = 1.
2. Initialize currentLoad = 0.
3. Traverse every package.
4. If currentLoad + weight exceeds capacity:
      - Increase requiredDays.
      - Start a new day with the current package.
5. Otherwise:
      - Add the package to currentLoad.
6. If requiredDays > days, return false.
7. If all packages are processed, return true.

Dry Run:

weights = {1, 2, 3, 4, 5}
days = 3
capacity = 6

Initial:
requiredDays = 1
currentLoad = 0

Iteration 1:
weight = 1

currentLoad + weight = 0 + 1 = 1

Capacity is not exceeded.
currentLoad = 1

Iteration 2:
weight = 2

currentLoad + weight = 1 + 2 = 3

Capacity is not exceeded.
currentLoad = 3

Iteration 3:
weight = 3

currentLoad + weight = 3 + 3 = 6

Capacity is not exceeded.
currentLoad = 6

Iteration 4:
weight = 4

currentLoad + weight = 6 + 4 = 10

10 > 6, so start a new day.

requiredDays = 2
currentLoad = 4

Iteration 5:
weight = 5

currentLoad + weight = 4 + 5 = 9

9 > 6, so start a new day.

requiredDays = 3
currentLoad = 5

Final:
requiredDays = 3
allowedDays = 3

Since requiredDays <= days, return true.

Shipping Distribution:

Day 1: 1 + 2 + 3 = 6
Day 2: 4
Day 3: 5

Time Complexity:
O(n), where n is the number of packages.
Every package is processed exactly once.

Space Complexity:
O(1), auxiliary space.
Only a constant number of variables are used.

Important:
- Package order cannot be changed.
- A package cannot be divided.
- Capacity must be at least the maximum package weight.
- Greedy simulation packs as many packages as possible each day.
- This function checks feasibility for a given capacity.
- It does not find the minimum capacity itself.

Learning:
This program builds the Feasibility Function.

For a fixed capacity, we check whether shipping is possible.

If a capacity is feasible, every larger capacity is also feasible.

This creates a monotonic pattern:

False False False True True True

In the next program, we will apply Binary Search
to find the minimum capacity for which this function
returns true.
*/
