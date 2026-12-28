#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE HISTOGRAM
// O(C^2)
int largestRectangleBrute(vector<int> &heights)
{
    int n = heights.size();
    int maxArea = 0;

    for (int i = 0; i < n; i++)
    {

        int minHeight = heights[i];

        for (int j = i; j < n; j++)
        {

            minHeight = min(minHeight, heights[j]);

            int width = j - i + 1;
            int area = minHeight * width;

            maxArea = max(maxArea, area);
        }
    }

    return maxArea;
}

// OPTIMAL HISTOGRAM USING STACK
// O(C)
int largestRectangleOptimal(vector<int> &heights)
{
    int n = heights.size();
    int maxArea = 0;

    stack<int> st;

    for (int i = 0; i <= n; i++)
    {

        int currentHeight = (i == n) ? 0 : heights[i];

        while (!st.empty() &&
               heights[st.top()] >= currentHeight)
        {

            int h = heights[st.top()];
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

            maxArea = max(maxArea, h * width);
        }

        if (i < n)
        {
            st.push(i);
        }
    }

    return maxArea;
}

// BRUTE FORCE MAXIMAL RECTANGLE
// O(R * C^2)
int maximalRectangleBrute(vector<vector<char>> &matrix)
{
    if (matrix.empty())
        return 0;

    int rows = matrix.size();
    int cols = matrix[0].size();

    vector<int> heights(cols, 0);
    int maxArea = 0;

    for (int i = 0; i < rows; i++)
    {

        // Build histogram for current row
        for (int j = 0; j < cols; j++)
        {

            if (matrix[i][j] == '1')
            {
                heights[j]++;
            }
            else
            {
                heights[j] = 0;
            }
        }

        maxArea = max(
            maxArea,
            largestRectangleBrute(heights));
    }

    return maxArea;
}

// OPTIMAL MAXIMAL RECTANGLE
// O(R * C)
int maximalRectangleOptimal(vector<vector<char>> &matrix)
{
    if (matrix.empty())
        return 0;

    int rows = matrix.size();
    int cols = matrix[0].size();

    vector<int> heights(cols, 0);
    int maxArea = 0;

    for (int i = 0; i < rows; i++)
    {

        // Update histogram heights
        for (int j = 0; j < cols; j++)
        {

            if (matrix[i][j] == '1')
            {
                heights[j]++;
            }
            else
            {
                heights[j] = 0;
            }
        }

        // Solve largest rectangle for current histogram
        maxArea = max(
            maxArea,
            largestRectangleOptimal(heights));
    }

    return maxArea;
}

int main()
{

    vector<vector<char>> matrix = {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}};

    cout << "Brute Force: "
         << maximalRectangleBrute(matrix) << endl;

    cout << "Optimal: "
         << maximalRectangleOptimal(matrix) << endl;

    return 0;
}