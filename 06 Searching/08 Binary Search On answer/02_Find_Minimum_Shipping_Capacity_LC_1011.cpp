
/*
Question:
Given an array of package weights and a number of days,
find the minimum truck capacity required to ship all packages
within the given number of days.

Conditions:
1. Packages must be shipped in the same order.
2. Each package must be shipped completely.
3. Total weight shipped in one day cannot exceed capacity.
4. We need to minimize the truck capacity.

Input:
weights = {1, 2, 3, 4, 5}
days = 3

Output:
6

Approach:
Binary Search on Answer + Greedy Feasibility.

1. The minimum possible capacity is the maximum package weight.
2. The maximum possible capacity is the sum of all package weights.
3. Apply Binary Search in this answer range.
4. For every mid, check whether shipping is possible within
   the given number of days.
5. If possible, store mid as a potential answer and search
   for a smaller capacity.
6. If not possible, search for a larger capacity.
7. Return the minimum feasible capacity.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

// Checks whether all packages can be shipped
// within the given number of days using this capacity.
bool canShip(vector<int> &weights, int days, long long capacity)
{
    int requiredDays = 1;
    long long currentLoad = 0;

    for (auto weight : weights)
    {
        if (currentLoad + weight > capacity)
        {
            requiredDays++;
            currentLoad = weight;
        }
        else
        {
            currentLoad += weight;
        }

        if (requiredDays > days)
        {
            return false;
        }
    }

    return true;
}
long long minimumShippingCapacity(vector<int> &weights, int days)
{
    if (weights.empty() || days <= 0)
    {
        return -1;
    }

    long long low = *max_element(weights.begin(), weights.end());
    long long high = 0;

    for (int weight : weights)
    {
        high += weight;
    }

    long long answer = high;

    while (low <= high)
    {
        long long mid = midpoint(low, high);

        if (canShip(weights, days, mid))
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
    vector<int> weights = {1, 2, 3, 4, 5};
    int days = 3;

    long long answer = minimumShippingCapacity(weights, days);

    cout << "Minimum Shipping Capacity: " << answer << endl;

    return 0;
}