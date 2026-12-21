
#include <bits/stdc++.h>
using namespace std;

vector<int> asteroidCollision(vector<int> &asteroids)
{

    // Stores the asteroids that survive.
    vector<int> st;

    for (int asteroid : asteroids)
    {
        
        bool alive = true;

        // Collision is possible only when:
        // Previous asteroid moves right (+)
        // Current asteroid moves left (-)
        while (alive && asteroid < 0 && !st.empty() && st.back() > 0)
        {

            int previous = st.back();

            // Previous asteroid is smaller.
            // It gets destroyed, so check again.
            if (previous < -asteroid)
            {
                st.pop_back();
            }

            // Both asteroids have equal size.
            // Both get destroyed.
            else if (previous == -asteroid)
            {
                st.pop_back();
                alive = false;
            }

            // Previous asteroid is larger.
            // Current asteroid gets destroyed.
            else
            {
                alive = false;
            }
        }

        // Add current asteroid only if it survives.
        if (alive)
        {
            st.push_back(asteroid);
        }
    }

    return st;
}

int main()
{

    vector<int> asteroids = {10, 2, -5};

    vector<int> result = asteroidCollision(asteroids);

    cout << "Surviving Asteroids: ";

    for (int asteroid : result)
    {
        cout << asteroid << " ";
    }

    cout << endl;

    return 0;
}
