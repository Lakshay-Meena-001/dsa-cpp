
#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution
{
public:
    bool isValid(string s)
    {

        // Step 1: Create an empty stack
        stack<char> st;

        // Step 2: Traverse the string
        for (char ch : s)
        {

            // Step 3: Push opening brackets
            if (ch == '(' || ch == '{' || ch == '[')
            {
                st.push(ch);
            }

            // Step 4: Handle closing brackets
            else
            {

                // No opening bracket available
                if (st.empty())
                {
                    return false;
                }

                // Get the most recent opening bracket
                char top = st.top();

                // Check matching pair
                if ((ch == ')' && top == '(') ||
                    (ch == '}' && top == '{') ||
                    (ch == ']' && top == '['))
                {

                    st.pop();
                }
                else
                {
                    return false;
                }
            }
        }

        // Step 5: All brackets must be matched
        return st.empty();
    }
};

int main()
{

    Solution obj;

    string s;
    cout << "Enter brackets: ";
    cin >> s;

    if (obj.isValid(s))
    {
        cout << "Valid Parentheses" << endl;
    }
    else
    {
        cout << "Invalid Parentheses" << endl;
    }

    return 0;
}
