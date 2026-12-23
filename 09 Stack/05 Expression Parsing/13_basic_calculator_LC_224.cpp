
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int calculate(string s)
    {

        long long result = 0;
        long long number = 0;
        int sign = 1;

        // Stack stores the previous result and sign
        // whenever we enter a new parenthesized expression.
        stack<long long> st;

        for (int i = 0; i < s.size(); i++)
        {

            char ch = s[i];

            // Build a multi-digit number.
            if (isdigit(ch))
            {
                number = number * 10 + (ch - '0');
            }

            // Finish the current number and set the next sign.
            else if (ch == '+')
            {
                result += sign * number;
                number = 0;
                sign = 1;
            }

            else if (ch == '-')
            {
                result += sign * number;
                number = 0;
                sign = -1;
            }

            // Save the outer context and start a new expression.
            else if (ch == '(')
            {
                st.push(result);
                st.push(sign);

                result = 0;
                number = 0;
                sign = 1;
            }

            // Finish the inner expression and merge it
            // with the previously saved outer context.
            else if (ch == ')')
            {
                result += sign * number;
                number = 0;

                int previousSign = st.top();
                st.pop();

                long long previousResult = st.top();
                st.pop();

                result = previousResult + previousSign * result;
                sign = 1;
            }

            // Ignore spaces.
        }

        // Add the final number because no operator
        // or closing parenthesis may follow it.
        result += sign * number;

        return static_cast<int>(result);
    }
};

int main()
{

    Solution sol;

    vector<string> tests = {
        "1 + 1",
        "2-1 + 2",
        "(1+(4+5+2)-3)+(6+8)",
        "1-(2-3)",
        "-(2+3)",
        "10+(20-(5+3))"};

    for (string s : tests)
    {
        cout << s << " = " << sol.calculate(s) << endl;
    }

    return 0;
}
