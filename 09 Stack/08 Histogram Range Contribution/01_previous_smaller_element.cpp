#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
// Har element ke left mein nearest smaller element search karo.
vector<int> previousSmallerBrute(vector<int> &arr)
{
    int n = arr.size();
    vector<int> ans(n, -1);

    for (int i = 0; i < n; i++)
    {

        for (int j = i - 1; j >= 0; j--)
        {

            if (arr[j] < arr[i])
            {
                ans[i] = arr[j];
                break;
            }
        }
    }

    return ans;
}

// OPTIMAL: O(n)
// Stack mein useful smaller candidates maintain karenge.
vector<int> previousSmallerOptimal(vector<int> &arr)
{
    int n = arr.size();
    vector<int> ans(n, -1);

    stack<int> st;

    for (int i = 0; i < n; i++)
    {

        // Current element se bade ya equal elements hatao.
        while (!st.empty() && st.top() >= arr[i])
        {
            st.pop();
        }

        // Stack ka top nearest smaller element hai.
        if (!st.empty())
        {
            ans[i] = st.top();
        }

        // Current element future elements ke liye candidate hai.
        st.push(arr[i]);
    }

    return ans;
}

int main()
{
    vector<int> arr = {4, 10, 5, 8, 20, 15, 3};

    vector<int> brute = previousSmallerBrute(arr);
    vector<int> optimal = previousSmallerOptimal(arr);

    cout << "Brute Force: ";
    for (int x : brute)
        cout << x << " ";

    cout << "\nOptimal: ";
    for (int x : optimal)
        cout << x << " ";

    return 0;
}