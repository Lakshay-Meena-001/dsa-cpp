#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

// BRUTE FORCE: O(n^2)
int sumSubarrayMinsBrute(vector<int> &arr)
{
    int n = arr.size();
    long long ans = 0;

    for (int i = 0; i < n; i++)
    {
        int minimum = INT_MAX;

        for (int j = i; j < n; j++)
        {

            minimum = min(minimum, arr[j]);

            ans = (ans + minimum) % MOD;
        }
    }

    return ans;
}

// OPTIMAL: O(n)
int sumSubarrayMinsOptimal(vector<int> &arr)
{
    int n = arr.size();

    vector<int> left(n), right(n);
    stack<int> st;

    // Find previous strictly smaller element.
    for (int i = 0; i < n; i++)
    {

        while (!st.empty() && arr[st.top()] >= arr[i])
        {
            st.pop();
        }

        left[i] = st.empty() ? i + 1 : i - st.top();

        st.push(i);
    }

    while (!st.empty())
    {
        st.pop();
    }

    // Find next smaller-or-equal element.
    for (int i = n - 1; i >= 0; i--)
    {

        while (!st.empty() && arr[st.top()] > arr[i])
        {
            st.pop();
        }

        right[i] = st.empty() ? n - i : st.top() - i;

        st.push(i);
    }

    long long ans = 0;

    // Calculate contribution of every element.
    for (int i = 0; i < n; i++)
    {

        long long contribution =
            1LL * arr[i] * left[i] * right[i];

        ans = (ans + contribution) % MOD;
    }

    return ans;
}

int main()
{
    vector<int> arr = {3, 1, 2, 4};

    cout << "Brute Force: "
         << sumSubarrayMinsBrute(arr) << endl;

    cout << "Optimal: "
         << sumSubarrayMinsOptimal(arr) << endl;

    return 0;
}