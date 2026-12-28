#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
int trapBrute(vector<int> &height)
{
    int n = height.size();
    int water = 0;

    for (int i = 0; i < n; i++)
    {

        int leftMax = 0;
        int rightMax = 0;

        // Find maximum height on left
        for (int j = 0; j <= i; j++)
        {
            leftMax = max(leftMax, height[j]);
        }

        // Find maximum height on right
        for (int j = i; j < n; j++)
        {
            rightMax = max(rightMax, height[j]);
        }

        int waterLevel = min(leftMax, rightMax);

        water += waterLevel - height[i];
    }

    return water;
}

// OPTIMAL STACK: O(n)
int trapOptimal(vector<int> &height)
{
    int n = height.size();
    int water = 0;

    stack<int> st;

    for (int i = 0; i < n; i++)
    {

        // Current building is taller than stack top.
        while (!st.empty() && height[i] > height[st.top()])
        {

            // Valley bottom
            int bottom = st.top();
            st.pop();

            // No left boundary available
            if (st.empty())
            {
                break;
            }

            int left = st.top();

            // Distance between boundaries
            int width = i - left - 1;

            // Water height above valley bottom
            int boundedHeight =
                min(height[left], height[i]) - height[bottom];

            water += width * boundedHeight;
        }

        st.push(i);
    }

    return water;
}

int main()
{
    vector<int> height = {4, 2, 0, 3, 2, 5};

    cout << "Brute Force: "
         << trapBrute(height) << endl;

    cout << "Optimal Stack: "
         << trapOptimal(height) << endl;

    return 0;
}