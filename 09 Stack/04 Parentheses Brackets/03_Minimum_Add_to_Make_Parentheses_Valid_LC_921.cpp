
#include <iostream>
#include <string>
using namespace std;

class Solution
{
public:
    int minAddToMakeValid(string s)
    {

        int open = 0;
        int add = 0;

        // Traverse every character
        for (char ch : s)
        {

            // Opening bracket
            if (ch == '(')
            {
                open++;
            }

            // Closing bracket
            else if (ch == ')')
            {

                // Matching opening bracket available
                if (open > 0)
                {
                    open--;
                }

                // No opening bracket available
                else
                {
                    add++;
                }
            }
        }

        // Missing opening + missing closing
        return add + open;
    }
};

int main()
{

    Solution obj;

    string s;

    cout << "Enter parentheses: ";
    cin >> s;

    cout << "Minimum insertions required: "
         << obj.minAddToMakeValid(s) << endl;

    return 0;
}
