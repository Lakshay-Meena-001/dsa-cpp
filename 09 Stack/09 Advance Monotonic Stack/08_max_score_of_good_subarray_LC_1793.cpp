#include <bits/stdc++.h>
using namespace std;

// Approach 1: Brute Force
int maximumScoreBrute(vector<int> &nums, int k)
{

    int n = nums.size();
    int answer = 0;

    // Every possible left boundary must include k.
    for (int left = 0; left <= k; left++)
    {

        int minimum = INT_MAX;

        // Every possible right boundary must include k.
        for (int right = k; right < n; right++)
        {

            minimum = min(minimum, nums[right]);

            // Include left element as well.
            // We can calculate the minimum incrementally
            // by initializing it with nums[k] and scanning
            // outward, but this version uses a fresh scan.
            int currentMin = INT_MAX;

            for (int i = left; i <= right; i++)
            {
                currentMin = min(currentMin, nums[i]);
            }

            int length = right - left + 1;

            answer = max(answer, currentMin * length);
        }
    }

    return answer;
}

// Approach 2: Two Pointers
int maximumScoreTwoPointers(vector<int> &nums, int k)
{

    int n = nums.size();

    int left = k;
    int right = k;

    int minimum = nums[k];

    int answer = minimum;

    while (left > 0 || right < n - 1)
    {

        // Prefer expanding toward the larger next element.
        if (left == 0)
        {

            right++;
        }
        else if (right == n - 1)
        {

            left--;
        }
        else if (nums[left - 1] > nums[right + 1])
        {

            left--;
        }
        else
        {

            right++;
        }

        // Update minimum of current subarray.
        minimum = min(minimum, nums[left]);
        minimum = min(minimum, nums[right]);

        int length = right - left + 1;

        answer = max(answer, minimum * length);
    }

    return answer;
}

// Approach 3: Monotonic Stack
int maximumScoreStack(vector<int> &nums, int k)
{

    int n = nums.size();

    vector<int> left(n);
    vector<int> right(n);

    stack<int> st;

    // Find previous strictly smaller element.
    for (int i = 0; i < n; i++)
    {

        while (!st.empty() &&
               nums[st.top()] >= nums[i])
        {

            st.pop();
        }

        left[i] = st.empty() ? 0 : st.top() + 1;

        st.push(i);
    }

    while (!st.empty())
    {
        st.pop();
    }

    // Find next strictly smaller element.
    for (int i = n - 1; i >= 0; i--)
    {

        while (!st.empty() && nums[st.top()] >= nums[i])
        {

            st.pop();
        }

        right[i] = st.empty() ? n - 1 : st.top() - 1;

        st.push(i);
    }

    int answer = 0;

    // Consider each element as the minimum.
    for (int i = 0; i < n; i++)
    {

        // The maximum interval must contain k.
        if (left[i] <= k && k <= right[i])
        {

            int length = right[i] - left[i] + 1;

            int score = nums[i] * length;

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

    cout << "Two Pointers: "
         << maximumScoreTwoPointers(nums, k) << endl;

    cout << "Monotonic Stack: "
         << maximumScoreStack(nums, k) << endl;

    return 0;
}