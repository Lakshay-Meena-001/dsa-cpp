#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
int maximumScoreBrute(vector<int> &nums, int k)
{
    int n = nums.size();
    int answer = 0;

    for (int l = 0; l <= k; l++)
    {

        int minimum = INT_MAX;

        for (int r = l; r < n; r++)
        {

            minimum = min(minimum, nums[r]);

            // Only consider subarrays containing k
            if (r >= k)
            {
                int length = r - l + 1;
                int score = minimum * length;

                answer = max(answer, score);
            }
        }
    }

    return answer;
}

// OPTIMAL: O(n)
int maximumScoreOptimal(vector<int> &nums, int k)
{
    int n = nums.size();

    vector<int> left(n, -1);
    vector<int> right(n, n);

    stack<int> st;

    // Find previous strictly smaller element
    for (int i = 0; i < n; i++)
    {

        while (!st.empty() && nums[st.top()] >= nums[i])
        {
            st.pop();
        }

        if (!st.empty())
        {
            left[i] = st.top();
        }

        st.push(i);
    }

    while (!st.empty())
    {
        st.pop();
    }

    // Find next strictly smaller element
    for (int i = n - 1; i >= 0; i--)
    {

        while (!st.empty() && nums[st.top()] >= nums[i])
        {
            st.pop();
        }

        if (!st.empty())
        {
            right[i] = st.top();
        }

        st.push(i);
    }

    int answer = 0;

    // Try every element as the minimum
    for (int i = 0; i < n; i++)
    {
        // The maximum valid range must contain k
        if (left[i] < k && k < right[i])
        {
            int width = right[i] - left[i] - 1;

            int score = nums[i] * width;

            answer = max(answer, score);
        }
    }

    return answer;
}

int main()
{
    vector<int> nums = {1, 4, 3, 7, 4, 5};
    int k = 3;

    cout << "Brute Force: "
         << maximumScoreBrute(nums, k) << endl;

    cout << "Optimal: "
         << maximumScoreOptimal(nums, k) << endl;

    return 0;
}