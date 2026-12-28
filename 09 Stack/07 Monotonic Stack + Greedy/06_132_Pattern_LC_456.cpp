
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    bool find132pattern(vector<int> &nums)
    {
        int n = nums.size();

        // Stores the possible 2 value
        int second = INT_MIN;

        // Stores possible 3 candidates
        stack<int> st;

        // Traverse from right to left
        for (int i = n - 1; i >= 0; i--)
        {

            // Current value can be 1
            if (nums[i] < second)
            {
                return true;
            }

            // Find a possible 2 smaller than current value
            while (!st.empty() && st.top() < nums[i])
            {

                second = st.top();
                st.pop();
            }

            // Store current value as a possible 3
            st.push(nums[i]);
        }

        return false;
    }
};

int main()
{

    Solution sol;

    vector<int> nums = {6, 12, 3, 4, 6, 11, 20};

    cout << boolalpha << sol.find132pattern(nums) << endl;

    return 0;
}
