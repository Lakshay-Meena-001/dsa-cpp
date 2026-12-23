
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int calculate(string s)
    {

        stack<long long> st;

        long long number = 0;
        char op = '+';

        int n = s.size();

        for (int i = 0; i <= n; i++)
        {

            // Use a sentinel '+' at the end to process
            // the final number in the expression.
            char ch = (i < n) ? s[i] : '+';

            // Build multi-digit numbers.
            if (i < n && isdigit(static_cast<unsigned char>(ch)))
            {
                number = number * 10 + (ch - '0');
            }

            // Process the number when an operator or
            // the end of the expression is encountered.
            else if (i == n || ch != ' ')
            {

                if (op == '+')
                {
                    st.push(number);
                }
                else if (op == '-')
                {
                    st.push(-number);
                }
                else if (op == '*')
                {
                    long long top = st.top();
                    st.pop();

                    st.push(top * number);
                }
                else if (op == '/')
                {
                    long long top = st.top();
                    st.pop();

                    st.push(top / number);
                }

                // Save the current operator for the next number.
                op = ch;
                number = 0;
            }
        }

        // Addition and subtraction are resolved by summing
        // all the terms remaining in the stack.
        long long answer = 0;

        while (!st.empty())
        {
            answer += st.top();
            st.pop();
        }

        return static_cast<int>(answer);
    }
};

int main()
{

    Solution sol;

    vector<string> tests = {
        "3+2*2",
        "3/2",
        "3+5 / 2",
        "14-3/2",
        "100+200*3-50/2"};

    for (string s : tests)
    {
        cout << s << " = " << sol.calculate(s) << endl;
    }

    return 0;
}
