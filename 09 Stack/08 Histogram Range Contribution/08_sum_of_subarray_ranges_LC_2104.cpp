#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
long long subArrayRangesBrute(vector<int> &arr)
{
    int n = arr.size();
    long long ans = 0;

    for (int i = 0; i < n; i++)
    {
        int mini = arr[i];
        int maxi = arr[i];

        for (int j = i; j < n; j++)
        {

            mini = min(mini, arr[j]);
            maxi = max(maxi, arr[j]);

            ans += (long long)maxi - mini;
        }
    }

    return ans;
}

// OPTIMAL: O(n)
long long subArrayRangesOptimal(vector<int> &arr)
{
    int n = arr.size();

    vector<int> leftMin(n), rightMin(n);
    vector<int> leftMax(n), rightMax(n);

    stack<int> st;

    // Previous strictly smaller
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && arr[st.top()] >= arr[i])
        {
            st.pop();
        }

        leftMin[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    while (!st.empty())
        st.pop();

    // Next smaller or equal
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && arr[st.top()] > arr[i])
        {
            st.pop();
        }

        rightMin[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }

    while (!st.empty())
        st.pop();

    // Previous strictly greater
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && arr[st.top()] <= arr[i])
        {
            st.pop();
        }

        leftMax[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }

    while (!st.empty())
        st.pop();

    // Next greater or equal
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && arr[st.top()] < arr[i])
        {
            st.pop();
        }

        rightMax[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }

    long long sumMin = 0;
    long long sumMax = 0;

    for (int i = 0; i < n; i++)
    {

        long long minContribution =
            1LL * arr[i] * leftMin[i] * rightMin[i];

        long long maxContribution =
            1LL * arr[i] * leftMax[i] * rightMax[i];

        sumMin += minContribution;
        sumMax += maxContribution;
    }

    return sumMax - sumMin;
}

int main()
{
    vector<int> arr = {1, 2, 3};

    cout << "Brute Force: "
         << subArrayRangesBrute(arr) << endl;

    cout << "Optimal: "
         << subArrayRangesOptimal(arr) << endl;

    return 0;
}