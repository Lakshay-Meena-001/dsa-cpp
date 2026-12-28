#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    vector<int> mostCompetitive(vector<int> &nums, int k)
    {
        vector<int> st;
        int n = nums.size();

        for (int i = 0; i < n; i++)
        {

            while (!st.empty() && st.back() > nums[i] && st.size() - 1 + (n - i) >= k)
            {

                st.pop_back();
            }

            if (st.size() < k)
            {
                st.push_back(nums[i]);
            }
        }

        return st;
    }
};

int main()
{
    Solution sol;

    vector<int> nums = {3, 5, 2, 6};
    int k = 2;

    vector<int> ans = sol.mostCompetitive(nums, k);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}