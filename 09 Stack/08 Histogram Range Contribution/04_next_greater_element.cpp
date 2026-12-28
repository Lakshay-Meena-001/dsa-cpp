#include <bits/stdc++.h>
using namespace std;

// BRUTE FORCE: O(n^2)
vector<int> nextGreaterBrute(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans(n, -1);

    for (int i = 0; i < n; i++) {

        // Search on the right side
        for (int j = i + 1; j < n; j++) {

            if (arr[j] > arr[i]) {
                ans[i] = arr[j];
                break;
            }
        }
    }

    return ans;
}

// OPTIMAL: O(n)
vector<int> nextGreaterOptimal(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans(n, -1);

    stack<int> st;

    // Traverse from right to left
    for (int i = n - 1; i >= 0; i--) {

        // Remove smaller or equal elements
        while (!st.empty() && st.top() <= arr[i]) {
            st.pop();
        }

        // Remaining top is nearest greater element
        if (!st.empty()) {
            ans[i] = st.top();
        }

        // Store current element for future elements
        st.push(arr[i]);
    }

    return ans;
}

int main() {
    vector<int> arr = {4, 10, 5, 8, 20, 15, 3};

    vector<int> brute = nextGreaterBrute(arr);
    vector<int> optimal = nextGreaterOptimal(arr);

    cout << "Brute Force: ";
    for (int x : brute) cout << x << " ";

    cout << "\nOptimal: ";
    for (int x : optimal) cout << x << " ";

    return 0;
}