
#include <bits/stdc++.h>
using namespace std;

vector<int> canSeePersonsCount(vector<int> &heights)
{
    int n = heights.size();

    vector<int> ans(n, 0);
    stack<int> st; // Stores indices

    for (int i = 0; i < n; i++)
    {

        // Current person is taller than previous persons.
        while (!st.empty() && heights[st.top()] < heights[i])
        {

            ans[st.top()]++;
            st.pop();
        }

        // Current person is also visible to the
        // nearest remaining person in the stack.
        if (!st.empty())
        {
            ans[st.top()]++;
        }

        st.push(i);
    }

    return ans;
}

int main()
{
    vector<int> heights = {10, 6, 8, 5, 11, 9};

    vector<int> ans = canSeePersonsCount(heights);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;
    return 0;
}
