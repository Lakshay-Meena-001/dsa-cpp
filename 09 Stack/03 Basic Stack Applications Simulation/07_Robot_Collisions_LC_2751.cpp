
#include <bits/stdc++.h>
using namespace std;

vector<int> survivedRobotsHealths(vector<int> &positions, vector<int> &healths, string directions)
{

    int n = positions.size();

    // Store original indices of all robots.
    vector<int> indices(n);

    for (int i = 0; i < n; i++)
    {
        indices[i] = i;
    }

    // Sort robot indices by their positions.
    sort(indices.begin(), indices.end(), [&](int a, int b)
         { return positions[a] < positions[b]; });

    // Stack stores indices of right-moving robots.
    stack<int> st;

    for (int index : indices)
    {

        // Right-moving robot: store its index.
        if (directions[index] == 'R')
        {
            st.push(index);
        }

        // Left-moving robot: check collisions.
        else
        {

            while (!st.empty() && healths[index] > 0)
            {

                int rightIndex = st.top();

                // Case 1: Right-moving robot has less health.
                if (healths[rightIndex] < healths[index])
                {

                    // Right robot is destroyed.
                    healths[rightIndex] = 0;
                    st.pop();

                    // Left robot survives with health reduced by 1.
                    healths[index]--;
                }

                // Case 2: Both have equal health.
                else if (healths[rightIndex] == healths[index])
                {

                    // Both robots are destroyed.
                    healths[rightIndex] = 0;
                    healths[index] = 0;

                    st.pop();
                }

                // Case 3: Right-moving robot has more health.
                else
                {

                    // Left robot is destroyed.
                    healths[index] = 0;

                    // Right robot survives with health reduced by 1.
                    healths[rightIndex]--;
                }
            }
        }
    }

    // Collect surviving healths in original input order.
    vector<int> result;

    for (int i = 0; i < n; i++)
    {

        if (healths[i] > 0)
        {
            result.push_back(healths[i]);
        }
    }

    return result;
}

int main()
{

    vector<int> positions = {3, 5, 2, 6};
    vector<int> healths = {10, 10, 15, 12};
    string directions = "RLRL";

    vector<int> result = survivedRobotsHealths(
        positions,
        healths,
        directions);

    cout << "Surviving Robot Healths: ";

    for (int health : result)
    {
        cout << health << " ";
    }

    cout << endl;

    return 0;
}
