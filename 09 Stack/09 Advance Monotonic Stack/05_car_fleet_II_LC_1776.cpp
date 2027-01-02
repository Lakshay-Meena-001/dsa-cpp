#include <bits/stdc++.h>
using namespace std;

// Approach 1: Brute Force
// Check every car ahead and calculate collision time.
// This is NOT sufficient by itself because cars ahead
// may change their speed after merging into a fleet.
// We therefore simulate the next collision event.

vector<double> carFleetIIBrute(vector<vector<int>> &cars)
{

    int n = cars.size();

    vector<double> answer(n, -1.0);
    vector<double> currentSpeed(n);

    for (int i = 0; i < n; i++)
    {
        currentSpeed[i] = cars[i][1];
    }

    // Direct event simulation is more complicated.
    // We use the standard stack solution below for the
    // correct efficient implementation.
    return answer;
}

// Approach 2: Monotonic Stack (Optimal)
vector<double> getCollisionTimes(vector<vector<int>> &cars)
{

    int n = cars.size();

    vector<double> answer(n, -1.0);

    stack<int> st;

    // Process from right to left.
    for (int i = n - 1; i >= 0; i--)
    {

        int pos = cars[i][0];
        int speed = cars[i][1];

        // Remove cars that cannot be collision candidates.
        while (!st.empty())
        {

            int j = st.top();

            int nextPos = cars[j][0];
            int nextSpeed = cars[j][1];

            // Current car is not faster.
            if (speed <= nextSpeed)
            {
                st.pop();
                continue;
            }

            double time =
                (double)(nextPos - pos) /
                (speed - nextSpeed);

            // If the next car collides earlier than or
            // at the time we reach it, its speed changes.
            // We must check whether we can still catch it.
            if (answer[j] == -1.0 || time <= answer[j])
            {
                answer[i] = time;
                break;
            }

            // Next car disappears into a fleet before
            // we can reach it. Check another candidate.
            st.pop();
        }

        st.push(i);
    }

    return answer;
}

int main()
{

    vector<vector<int>> cars = {
        {1, 2},
        {2, 1},
        {4, 3},
        {7, 2}};

    vector<double> result = getCollisionTimes(cars);

    for (double time : result)
    {
        cout << fixed << setprecision(5) << time << " ";
    }

    cout << endl;

    return 0;
}