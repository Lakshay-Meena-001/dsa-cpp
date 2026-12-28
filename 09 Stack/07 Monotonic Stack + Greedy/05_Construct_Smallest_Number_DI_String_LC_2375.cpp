#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string smallestNumber(string pattern)
    {
        string ans;
        stack<int> st;

        for (int i = 0; i <= pattern.size(); i++)
        {

            // Push the next smallest digit
            st.push(i + 1);

            // Flush stack when increasing condition is found
            if (i == pattern.size() || pattern[i] == 'I')
            {
                while (!st.empty())
                {
                    ans += to_string(st.top());
                    st.pop();
                }
            }
        }

        return ans;
    }
};

int main()
{
    Solution sol;

    string pattern = "DID";

    cout << sol.smallestNumber(pattern) << endl;

    return 0;
}