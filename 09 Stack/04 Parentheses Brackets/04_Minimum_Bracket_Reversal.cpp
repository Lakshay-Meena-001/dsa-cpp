
#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution
{
public:
    int countMinReversals(string s)
    {

        int n = s.length();

        // Step 1: Odd length is impossible
        if (n % 2 != 0)
        {
            return -1;
        }

        stack<char> st;

        // Step 2: Remove balanced pairs
        for (char ch : s)
        {

            if (ch == '{')
            {

                // Match with previous unmatched '}'
                if (!st.empty() && st.top() == '}')
                {
                    st.pop();
                }
                else
                {
                    st.push(ch);
                }
            }

            else if (ch == '}')
            {

                st.push(ch);
            }
        }

        // Step 3: Count unmatched brackets
        int open = 0;
        int close = 0;

        while (!st.empty())
        {

            if (st.top() == '{')
            {
                open++;
            }
            else
            {
                close++;
            }

            st.pop();
        }

        // Step 4: Calculate minimum reversals
        int ans = (open + 1) / 2 + (close + 1) / 2;

        return ans;
    }
};

int main()
{

    Solution obj;

    string s;

    cout << "Enter curly brackets: ";
    cin >> s;

    cout << "Minimum reversals required: "
         << obj.countMinReversals(s) << endl;

    return 0;
}
