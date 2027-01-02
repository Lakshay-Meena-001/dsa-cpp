
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE SIMULATION
int totalStepsBrute(vector<int> &nums)
{

    vector<int> arr = nums;
    int steps = 0;

    while (true)
    {

        vector<int> next;
        next.push_back(arr[0]);

        bool deleted = false;

        for (int i = 1; i < arr.size(); i++)
        {

            // Compare with previous element
            // from the current round's array
            if (arr[i - 1] > arr[i])
            {
                deleted = true;
            }
            else
            {
                next.push_back(arr[i]);
            }
        }

        if (!deleted)
        {
            break;
        }

        steps++;
        arr = next;
    }

    return steps;
}

// APPROACH 2: OPTIMAL MONOTONIC STACK
int totalStepsOptimal(vector<int> &nums)
{

    // Pair: {value, deletionSteps}
    stack<pair<int, int>> st;

    int ans = 0;

    for (int x : nums)
    {

        int cnt = 0;

        // Remove elements which are <= current value
        while (!st.empty() && st.top().first <= x)
        {

            cnt = max(cnt, st.top().second);

            st.pop();
        }

        // No greater surviving element on the left
        if (st.empty())
        {
            cnt = 0;
        }
        else
        {
            // Current element is deleted
            // one round after previous removals
            cnt++;
        }

        st.push({x, cnt});

        ans = max(ans, cnt);
    }

    return ans;
}

int main()
{

    vector<int> nums = {10, 5, 7, 3, 12, 4, 9};

    cout << "Brute Force: "
         << totalStepsBrute(nums) << endl;

    cout << "Optimal Stack: "
         << totalStepsOptimal(nums) << endl;

    return 0;
}
