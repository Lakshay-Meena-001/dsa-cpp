
#include <bits/stdc++.h>
using namespace std;

// APPROACH 1: BRUTE FORCE
// Try every subarray, sort it and check the complete array.
int shortestUnsortedBrute(vector<int> &arr)
{
    int n = arr.size();
    int ans = n;

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {

            vector<int> temp = arr;

            sort(temp.begin() + i, temp.begin() + j + 1);

            if (is_sorted(temp.begin(), temp.end()))
            {
                ans = min(ans, j - i + 1);
            }
        }
    }

    return is_sorted(arr.begin(), arr.end()) ? 0 : ans;
}

// APPROACH 2: TWO DIRECTIONAL SCANS
// Find boundaries using maximum and minimum values.
int shortestUnsortedTwoScan(vector<int> &arr)
{
    int n = arr.size();

    int left = n;
    int right = -1;

    // Left to right: find right boundary
    int maxSeen = INT_MIN;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] < maxSeen)
        {
            right = i;
        }

        maxSeen = max(maxSeen, arr[i]);
    }

    // Already sorted
    if (right == -1)
    {
        return 0;
    }

    // Right to left: find left boundary
    int minSeen = INT_MAX;

    for (int i = n - 1; i >= 0; i--)
    {
        if (arr[i] > minSeen)
        {
            left = i;
        }

        minSeen = min(minSeen, arr[i]);
    }

    return right - left + 1;
}

// APPROACH 3: MONOTONIC STACK
int shortestUnsortedStack(vector<int> &arr)
{
    int n = arr.size();

    int left = n;
    int right = -1;

    stack<int> st;

    // PASS 1: Left to right
    // Find the left boundary.
    // Maintain increasing values in the stack.

    for (int i = 0; i < n; i++)
    {

        while (!st.empty() &&
               arr[st.top()] > arr[i])
        {

            left = min(left, st.top());
            st.pop();
        }

        st.push(i);
    }

    // Clear stack before the second pass
    while (!st.empty())
    {
        st.pop();
    }

    // PASS 2: Right to left
    // Find the right boundary.
    // Maintain decreasing values in the stack.

    for (int i = n - 1; i >= 0; i--)
    {

        while (!st.empty() &&
               arr[st.top()] < arr[i])
        {

            right = max(right, st.top());
            st.pop();
        }

        st.push(i);
    }

    // Array is already sorted
    if (right == -1)
    {
        return 0;
    }

    return right - left + 1;
}

int main()
{

    vector<int> arr = {2, 6, 4, 8, 10, 9, 15};

    cout << "Brute Force: "
         << shortestUnsortedBrute(arr) << endl;

    cout << "Two Scans: "
         << shortestUnsortedTwoScan(arr) << endl;

    cout << "Monotonic Stack: "
         << shortestUnsortedStack(arr) << endl;

    return 0;
}
