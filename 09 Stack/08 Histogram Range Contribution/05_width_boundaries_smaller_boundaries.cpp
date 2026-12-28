#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
// Har element ke liye left aur right smaller boundary search karo.
vector<int> widthBrute(vector<int> &arr)
{
    int n = arr.size();
    vector<int> ans(n, 0);

    for (int i = 0; i < n; i++)
    {

        int left = i - 1;
        int right = i + 1;

        // Nearest smaller element on left
        while (left >= 0 && arr[left] >= arr[i])
        {
            left--;
        }

        // Nearest smaller element on right
        while (right < n && arr[right] >= arr[i])
        {
            right++;
        }

        ans[i] = right - left - 1;
    }

    return ans;
}

// OPTIMAL: O(n)
// Stack se left aur right smaller boundaries find karo.
vector<int> widthOptimal(vector<int> &arr)
{
    int n = arr.size();

    vector<int> pse(n, -1);
    vector<int> nse(n, n);
    vector<int> ans(n);

    stack<int> st;

    // Find Previous Smaller Element
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && arr[st.top()] >= arr[i])
        {
            st.pop();
        }

        if (!st.empty())
        {
            pse[i] = st.top();
        }

        st.push(i);
    }

    // Clear stack for next traversal
    while (!st.empty())
    {
        st.pop();
    }

    // Find Next Smaller Element
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && arr[st.top()] >= arr[i])
        {
            st.pop();
        }

        if (!st.empty())
        {
            nse[i] = st.top();
        }

        st.push(i);
    }

    // Calculate width
    for (int i = 0; i < n; i++)
    {
        ans[i] = nse[i] - pse[i] - 1;
    }

    return ans;
}

int main()
{
    vector<int> arr = {2, 1, 5, 6, 2, 3};

    vector<int> brute = widthBrute(arr);
    vector<int> optimal = widthOptimal(arr);

    cout << "Brute Force: ";
    for (int x : brute)
        cout << x << " ";

    cout << "\nOptimal: ";
    for (int x : optimal)
        cout << x << " ";

    return 0;
}