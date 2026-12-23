
#include <bits/stdc++.h>
using namespace std;

vector<int> previousSmallerElement(vector<int> &arr)
{
    int n = arr.size();

    vector<int> ans(n, -1);
    stack<int> st; // Stores indices

    for (int i = 0; i < n; i++)
    {

        while (!st.empty() && arr[st.top()] >= arr[i])
        {
            st.pop();
        }

        if (!st.empty())
        {
            ans[i] = arr[st.top()];
        }

        st.push(i);
    }

    return ans;
}

int main()
{
    vector<int> arr = {4, 8, 5, 2, 25};

    vector<int> ans = previousSmallerElement(arr);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;
    return 0;
}
