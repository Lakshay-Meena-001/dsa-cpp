
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    bool parseBoolExpr(string expression)
    {

        stack<char> st;

        for (char ch : expression)
        {

            // Parentheses and commas do not need to be stored.
            if (ch == '(' || ch == ',')
            {
                continue;
            }

            // Store operators and Boolean values.
            if (ch != ')')
            {
                st.push(ch);
                continue;
            }

            // Collect all Boolean operands of the current expression.
            bool hasTrue = false;
            bool hasFalse = false;

            while (!st.empty() && st.top() != '!' &&
                   st.top() != '&' && st.top() != '|')
            {

                char value = st.top();
                st.pop();

                if (value == 't')
                {
                    hasTrue = true;
                }
                else
                {
                    hasFalse = true;
                }
            }

            // The operator is immediately before the current expression.
            char op = st.top();
            st.pop();

            bool result = false;

            if (op == '!')
            {
                result = hasFalse;
            }
            else if (op == '&')
            {
                result = !hasFalse;
            }
            else if (op == '|')
            {
                result = hasTrue;
            }

            // Store the evaluated result for the outer expression.
            st.push(result ? 't' : 'f');
        }

        return st.top() == 't';
    }
};

int main()
{

    Solution sol;

    vector<string> tests = {
        "!(f)",
        "|(f,t)",
        "&(t,f)",
        "&(|(t,f),!(f))",
        "|(&(t,t,t),!(t))"};

    for (string expression : tests)
    {
        cout << expression << " -> "
             << boolalpha << sol.parseBoolExpr(expression)
             << endl;
    }

    return 0;
}
