#include <bits/stdc++.h>
using namespace std;

// Brute Force: Check every possible pair
int maxWidthRampBrute(vector<int> &arr)
{
    int n = arr.size();
    int ans = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {

            if (arr[i] <= arr[j])
            {
                ans = max(ans, j - i);
            }
        }
    }

    return ans;
}

// Optimal: Monotonic Stack
int maxWidthRampOptimal(vector<int> &arr)
{
    int n = arr.size();

    // Store indices of prefix minimum values
    stack<int> st;

    for (int i = 0; i < n; i++)
    {

        // Push only if current value is a new minimum
        if (st.empty() || arr[i] < arr[st.top()])
        {
            st.push(i);
        }
    }

    int ans = 0;

    // Traverse from right to left
    for (int j = n - 1; j >= 0; j--)
    {

        // Find valid left candidates
        while (!st.empty() && arr[st.top()] <= arr[j])
        {

            ans = max(ans, j - st.top());

            st.pop();
        }
    }

    return ans;
}

int main()
{

    vector<int> arr = {6, 0, 8, 2, 1, 5};

    cout << "Brute Force: "
         << maxWidthRampBrute(arr) << endl;

    cout << "Optimal: "
         << maxWidthRampOptimal(arr) << endl;

    return 0;
}