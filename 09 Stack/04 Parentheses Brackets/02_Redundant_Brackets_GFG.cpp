
#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution
{
public:
    bool hasRedundantBrackets(string s)
    {

        stack<char> st;

        for (char ch : s)
        {

            // Closing bracket found
            if (ch == ')')
            {

                bool operatorFound = false;

                // Process everything inside current brackets
                while (!st.empty() && st.top() != '(')
                {

                    char top = st.top();
                    st.pop();

                    // Check for operators
                    if (top == '+' || top == '-' || top == '*' || top == '/')
                    {

                        operatorFound = true;
                    }
                }

                // Remove opening bracket
                if (!st.empty())
                {
                    st.pop();
                }

                // No operator inside brackets
                if (!operatorFound)
                {
                    return true;
                }
            }

            else
            {
                // Push operands, operators and opening brackets
                st.push(ch);
            }
        }

        // No redundant brackets found
        return false;
    }
};

int main()
{

    Solution obj;

    string expression;

    cout << "Enter expression: ";
    cin >> expression;

    if (obj.hasRedundantBrackets(expression))
    {
        cout << "Redundant Brackets Found" << endl;
    }
    else
    {
        cout << "No Redundant Brackets" << endl;
    }

    return 0;
}
