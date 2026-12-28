#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string removeDuplicateLetters(string s)
    {
        vector<int> freq(26, 0);
        vector<bool> visited(26, false);

        // Count frequency of every character
        for (char ch : s)
        {
            freq[ch - 'a']++;
        }

        string st;

        for (char ch : s)
        {

            // Current character has been processed
            freq[ch - 'a']--;

            // Already present in answer
            if (visited[ch - 'a'])
            {
                continue;
            }

            // Remove larger characters if they appear again later
            while (!st.empty() && st.back() > ch && freq[st.back() - 'a'] > 0)
            {

                visited[st.back() - 'a'] = false;
                st.pop_back();
            }

            // Add current character
            st.push_back(ch);
            visited[ch - 'a'] = true;
        }

        return st;
    }
};

int main()
{
    Solution sol;

    string s = "cbacdcbc";

    cout << sol.removeDuplicateLetters(s) << endl;

    return 0;
}