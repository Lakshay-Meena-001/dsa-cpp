
/*
Question:
Given an array bloomDay, where bloomDay[i] represents
the day on which the i-th flower blooms, make m bouquets.

Each bouquet must contain exactly k adjacent flowers.
A flower can be used in only one bouquet.

Find the minimum number of days required to make
at least m bouquets.

Input:
bloomDay = {1, 10, 3, 10, 2}
m = 3
k = 1

Output:
3

Approach:
Binary Search on Answer + Greedy Feasibility.

1. If total flowers are fewer than m * k,
   making the required bouquets is impossible.
2. Minimum possible day is the minimum bloom day.
3. Maximum possible day is the maximum bloom day.
4. Apply Binary Search in this day range.
5. For every mid, check whether m bouquets
   can be created using adjacent bloomed flowers.
6. If feasible, search for an earlier day.
7. Otherwise, search for a later day.
8. Return the minimum feasible day.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether at least m bouquets can be made
// by the given day using k adjacent flowers per bouquet.
bool canMakeBouquets(vector<int> &bloomDay, int m, int k, int day)
{
    int bouquets = 0;
    int consecutiveFlowers = 0;

    for (int bloom : bloomDay)
    {
        if (bloom <= day)
        {
            consecutiveFlowers++;

            // Create one bouquet when k adjacent
            // flowers have bloomed.
            if (consecutiveFlowers == k)
            {
                bouquets++;
                consecutiveFlowers = 0;
            }
        }
        else
        {
            // An unbloomed flower breaks adjacency.
            consecutiveFlowers = 0;
        }

        // Stop if the required bouquets are already made.
        if (bouquets >= m)
        {
            return true;
        }
    }

    return false;
}

// Finds the minimum number of days required.
int minimumDays(vector<int> &bloomDay, int m, int k)
{
    long long requiredFlowers = 1LL * m * k;

    if (bloomDay.empty() || requiredFlowers > bloomDay.size())
    {
        return -1;
    }

    int low = *min_element(bloomDay.begin(), bloomDay.end());
    int high = *max_element(bloomDay.begin(), bloomDay.end());

    int answer = high;

    // Binary Search on the answer space.
    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (canMakeBouquets(bloomDay, m, k, mid))
        {
            // Current day is feasible.
            answer = mid;

            // Try to find an earlier feasible day.
            high = mid - 1;
        }
        else
        {
            // More flowers need to bloom.
            low = mid + 1;
        }
    }

    return answer;
}

int main()
{
    vector<int> bloomDay = {1, 10, 3, 10, 2};

    int m = 3;
    int k = 1;

    int answer = minimumDays(bloomDay, m, k);

    cout << "Minimum Days Required: " << answer << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer + Greedy Feasibility Checking.
First True Binary Search.

Step-by-Step Algorithm:

1. Calculate required flowers = m * k.

2. If required flowers exceed total flowers:
   - Return -1 because the task is impossible.

3. Initialize:
   low = minimum bloom day.
   high = maximum bloom day.

4. Calculate mid:
   mid = low + (high - low) / 2.

5. Call canMakeBouquets() to check feasibility.

6. If feasible:
   - Store mid as answer.
   - Search left for an earlier day.
   - high = mid - 1.

7. If not feasible:
   - Search right for a later day.
   - low = mid + 1.

8. When low > high, return answer.

Dry Run:

Input:
bloomDay = {1, 10, 3, 10, 2}
m = 3
k = 1

Required flowers = 3 * 1 = 3

Initial:
low = 1
high = 10

Iteration 1:
mid = 5

Check day = 5:

Flower 1: Bloomed
Bouquets = 1

Flower 10: Not bloomed
Bouquets = 1

Flower 3: Bloomed
Bouquets = 2

Flower 10: Not bloomed
Bouquets = 2

Flower 2: Bloomed
Bouquets = 3

3 >= 3, feasible.

answer = 5
high = 4

Iteration 2:
low = 1
high = 4
mid = 2

Check day = 2:

Flower 1: Bloomed
Bouquets = 1

Flower 10: Not bloomed
Reset consecutive count.

Flower 3: Not bloomed
Reset consecutive count.

Flower 10: Not bloomed
Reset consecutive count.

Flower 2: Bloomed
Bouquets = 2

2 < 3, not feasible.

low = 3

Iteration 3:
low = 3
high = 4
mid = 3

Check day = 3:

Flower 1: Bloomed
Bouquets = 1

Flower 10: Not bloomed
Reset consecutive count.

Flower 3: Bloomed
Bouquets = 2

Flower 10: Not bloomed
Reset consecutive count.

Flower 2: Bloomed
Bouquets = 3

3 >= 3, feasible.

answer = 3
high = 2

Now:
low = 3
high = 2

Search ends.

Final Answer:
3

Time Complexity:

Let:
n = number of flowers
D = maximum bloom day - minimum bloom day + 1

1. Finding minimum and maximum: O(n)
2. Each feasibility check: O(n)
3. Binary Search iterations: O(log D)

Overall Time Complexity:
O(n * log D)

Space Complexity:
O(1) auxiliary space.

Important:

1. Flowers must be adjacent by their original array positions.
2. An unbloomed flower breaks the current group.
3. A flower cannot be reused in another bouquet.
4. We reset consecutiveFlowers after making a bouquet.
5. We use 1LL * m * k to prevent integer overflow.
6. If m * k > n, answer is -1.
7. Feasibility is monotonic:
   F F F T T T ...
8. This is First True Binary Search.

Learning:

Koko:
Fix eating speed and calculate required hours.

Bouquets:
Fix day and calculate possible bouquets.

Both use the same Binary Search on Answer pattern,
but their feasibility checkers are different.
*/
