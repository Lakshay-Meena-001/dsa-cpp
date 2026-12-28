#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
int largestRectangleBrute(vector<int> &heights)
{
    int n = heights.size();
    int maxArea = 0;

    for (int i = 0; i < n; i++)
    {

        int height = heights[i];

        // Find left boundary
        int left = i;
        while (left >= 0 && heights[left] >= height)
        {
            left--;
        }

        // Find right boundary
        int right = i;
        while (right < n && heights[right] >= height)
        {
            right++;
        }

        int width = right - left - 1;
        int area = height * width;

        maxArea = max(maxArea, area);
    }

    return maxArea;
}

// OPTIMAL: O(n)
int largestRectangleOptimal(vector<int> &heights)
{
    int n = heights.size();
    int maxArea = 0;

    stack<int> st;

    // Extra iteration acts as a smaller bar to
    // process all remaining bars in the stack.
    for (int i = 0; i <= n; i++)
    {

        int currentHeight = (i == n) ? 0 : heights[i];

        while (!st.empty() &&
               heights[st.top()] >= currentHeight)
        {

            int height = heights[st.top()];
            st.pop();

            int width;

            if (st.empty())
            {
                width = i;
            }
            else
            {
                width = i - st.top() - 1;
            }

            int area = height * width;
            maxArea = max(maxArea, area);
        }

        if (i < n)
        {
            st.push(i);
        }
    }

    return maxArea;
}

int main()
{
    vector<int> heights = {2, 1, 5, 6, 2, 3};

    int brute = largestRectangleBrute(heights);
    int optimal = largestRectangleOptimal(heights);

    cout << "Brute Force: " << brute << endl;
    cout << "Optimal: " << optimal << endl;

    return 0;
}