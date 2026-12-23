
#include <bits/stdc++.h>
using namespace std;

vector<int> previousGreater(vector<int> &arr)
{

    int n = arr.size();

    vector<int> ans(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++)
    {

        // agar element stack ke top se chhota ya barabar hai to pop kar do
        while (!st.empty() && st.top() <= arr[i])
        {
            st.pop();
        }

        // agar stack empty nahi hai to top element ko answer me daal do
        if (!st.empty())
        {
            ans[i] = st.top();
        }

        // current element ko stack me push kar do
        st.push(arr[i]);
    }

    return ans;
}

int main()
{

    vector<int> arr = {4, 2, 7, 3, 5};

    vector<int> ans = previousGreater(arr);

    cout << "Previous Greater Elements: ";

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
