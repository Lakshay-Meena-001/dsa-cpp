
#include <iostream>
#include <stack>
#include <string>
#include <algorithm>
using namespace std;

class Solution
{
public:
    int longestValidParentheses(string s)
    {

        stack<int> st;

        // Dummy boundary
        st.push(-1);

        int maxLength = 0;

        // Traverse string using index
        for (int i = 0; i < s.length(); i++)
        {

            // Opening bracket
            if (s[i] == '(')
            {

                st.push(i);
            }

            // Closing bracket
            else
            {

                // Remove previous unmatched boundary
                st.pop();

                // No valid opening boundary remains
                if (st.empty())
                {

                    // Current closing bracket becomes new boundary
                    st.push(i);
                }

                else
                {

                    // Calculate valid substring length
                    int currentLength = i - st.top();

                    maxLength = max(maxLength, currentLength);
                }
            }
        }

        return maxLength;
    }
};

int main()
{

    Solution obj;

    string s;

    cout << "Enter parentheses: ";
    cin >> s;

    cout << "Longest valid parentheses length: "
         << obj.longestValidParentheses(s) << endl;

    return 0;
}
