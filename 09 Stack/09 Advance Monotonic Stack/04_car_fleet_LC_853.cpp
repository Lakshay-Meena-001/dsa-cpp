#include <bits/stdc++.h>
using namespace std;

// Approach 1: Sorting + Greedy
int carFleetGreedy(int target, vector<int> &position, vector<int> &speed)
{

    int n = position.size();

    vector<pair<int, int>> cars;

    for (int i = 0; i < n; i++)
    {
        cars.push_back({position[i], speed[i]});
    }

    // Nearest car to target first
    sort(cars.rbegin(), cars.rend());

    int fleets = 0;
    double previousTime = 0;

    for (auto &car : cars)
    {

        int pos = car.first;
        int spd = car.second;

        double time = (double)(target - pos) / spd;

        // New fleet only if it cannot catch
        // the fleet ahead.
        if (time > previousTime)
        {
            fleets++;
            previousTime = time;
        }
    }

    return fleets;
}

// Approach 2: Monotonic Stack
int carFleetStack(int target, vector<int> &position, vector<int> &speed)
{

    int n = position.size();

    vector<pair<int, int>> cars;

    for (int i = 0; i < n; i++)
    {
        cars.push_back({position[i], speed[i]});
    }

    sort(cars.rbegin(), cars.rend());

    stack<double> st;

    for (auto &car : cars)
    {

        int pos = car.first;
        int spd = car.second;

        double time = (double)(target - pos) / spd;

        // Greater arrival time means a new fleet.
        if (st.empty() || time > st.top())
        {
            st.push(time);
        }

        // Otherwise, this car merges into
        // the fleet ahead.
    }

    return st.size();
}

int main()
{

    int target = 12;

    vector<int> position = {10, 8, 0, 5, 3};
    vector<int> speed = {2, 4, 1, 1, 3};

    cout << "Greedy Answer: "
         << carFleetGreedy(target, position, speed)
         << endl;

    cout << "Stack Answer: "
         << carFleetStack(target, position, speed)
         << endl;

    return 0;
}