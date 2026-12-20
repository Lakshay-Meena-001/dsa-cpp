
#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    // Check whether we can place at least m balls
    // while maintaining minimum distance dist.
    bool isPossible(vector<int> &position, int m, int dist)
    {
        // Place the first ball in the first basket.
        int ballsPlaced = 1;

        // Track the last placed ball's position.
        int lastPosition = position[0];

        // Try placing remaining balls greedily.
        for (int i = 1; i < position.size(); i++)
        {
            // Check minimum required distance.
            if (position[i] - lastPosition >= dist)
            {
                ballsPlaced++;

                lastPosition = position[i];
            }

            // Required number of balls successfully placed.
            if (ballsPlaced >= m)
            {
                return true;
            }
        }

        // Could not place enough balls.
        return false;
    }

public:
    int maxDistance(vector<int> &position, int m)
    {
        // Step 1: Sort basket positions.
        sort(position.begin(), position.end());

        // Step 2: Define answer search space.
        int low = 1;

        int high = position.back() - position.front();

        // Step 3: Binary Search for maximum feasible distance.
        while (low < high)
        {
            // Upper mid prevents infinite loop.
            int mid = low + (high - low + 1) / 2;

            // Check whether current distance is possible.
            if (isPossible(position, m, mid))
            {
                // Current distance is possible.
                // Try finding a larger distance.
                low = mid;
            }
            else
            {
                // Current distance is not possible.
                // Search smaller distances.
                high = mid - 1;
            }
        }

        // Step 4: Return maximum feasible distance.
        return low;
    }
};

int main()
{
    Solution obj;

    vector<int> position = {1, 2, 3, 4, 7};

    int m = 3;

    cout << obj.maxDistance(position, m) << endl;

    return 0;
}
