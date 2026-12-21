
#include <iostream>
#include <string>
using namespace std;

class Solution
{
public:
    string removeOuterParentheses(string s)
    {

        int depth = 0;

        string result = "";

        // Traverse every character
        for (char ch : s)
        {

            // Opening bracket
            if (ch == '(')
            {

                // Not an outermost opening bracket
                if (depth > 0)
                {
                    result += ch;
                }

                // Increase nesting depth
                depth++;
            }

            // Closing bracket
            else if (ch == ')')
            {

                // Decrease nesting depth
                depth--;

                // Not an outermost closing bracket
                if (depth > 0)
                {
                    result += ch;
                }
            }
        }

        return result;
    }
};

int main()
{

    Solution obj;

    string s;

    cout << "Enter valid parentheses: ";
    cin >> s;

    cout << "After removing outermost parentheses: "
         << obj.removeOuterParentheses(s) << endl;

    return 0;
}
