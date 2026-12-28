#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
long long maximumSumOfHeightsBrute(vector<int> &maxHeights)
{
    int n = maxHeights.size();
    long long answer = 0;

    for (int peak = 0; peak < n; peak++)
    {

        vector<int> heights = maxHeights;

        // Build left side of mountain
        for (int i = peak - 1; i >= 0; i--)
        {
            heights[i] = min(heights[i], heights[i + 1]);
        }

        // Build right side of mountain
        for (int i = peak + 1; i < n; i++)
        {
            heights[i] = min(heights[i], heights[i - 1]);
        }

        long long sum = 0;

        for (int h : heights)
        {
            sum += h;
        }

        answer = max(answer, sum);
    }

    return answer;
}

// OPTIMAL: O(n)
long long maximumSumOfHeightsOptimal(vector<int> &maxHeights)
{
    int n = maxHeights.size();

    vector<long long> left(n), right(n);
    stack<int> st;

    // Calculate maximum possible sum on left
    for (int i = 0; i < n; i++)
    {

        while (!st.empty() &&
               maxHeights[st.top()] >= maxHeights[i])
        {
            st.pop();
        }

        if (st.empty())
        {
            left[i] = 1LL * maxHeights[i] * (i + 1);
        }
        else
        {
            int j = st.top();

            left[i] = left[j] +
                      1LL * maxHeights[i] * (i - j);
        }

        st.push(i);
    }

    while (!st.empty())
    {
        st.pop();
    }

    // Calculate maximum possible sum on right
    for (int i = n - 1; i >= 0; i--)
    {

        while (!st.empty() &&
               maxHeights[st.top()] >= maxHeights[i])
        {
            st.pop();
        }

        if (st.empty())
        {
            right[i] = 1LL * maxHeights[i] * (n - i);
        }
        else
        {
            int j = st.top();

            right[i] = right[j] +
                       1LL * maxHeights[i] * (j - i);
        }

        st.push(i);
    }

    long long answer = 0;

    // Try every index as the peak
    for (int i = 0; i < n; i++)
    {

        long long total =
            left[i] + right[i] - maxHeights[i];

        answer = max(answer, total);
    }

    return answer;
}

int main()
{
    vector<int> maxHeights = {5, 3, 4, 1, 1};

    cout << "Brute Force: "
         << maximumSumOfHeightsBrute(maxHeights) << endl;

    cout << "Optimal: "
         << maximumSumOfHeightsOptimal(maxHeights) << endl;

    return 0;
}