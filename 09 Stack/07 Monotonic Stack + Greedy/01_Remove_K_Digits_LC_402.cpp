#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string removeKdigits(string num, int k)
    {
        string st;

        // Step 1: Process every digit
        for (char digit : num)
        {

            // Step 2: Remove larger previous digits
            while (!st.empty() && k > 0 && st.back() > digit)
            {
                st.pop_back();
                k--;
            }

            // Step 3: Add current digit
            st.push_back(digit);
        }

        // Step 4: If deletions remain, remove from the end
        while (k > 0 && !st.empty())
        {
            st.pop_back();
            k--;
        }

        // Step 5: Remove leading zeros
        int i = 0;

        while (i < st.size() && st[i] == '0')
        {
            i++;
        }

        st = st.substr(i);

        // Step 6: Handle empty result
        return st.empty() ? "0" : st;
    }
};

int main()
{
    Solution sol;

    string num = "1432219";
    int k = 3;

    cout << sol.removeKdigits(num, k) << endl;

    return 0;
}