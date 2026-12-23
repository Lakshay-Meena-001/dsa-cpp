
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string decodeString(string s)
    {

        stack<int> countStack;
        stack<string> stringStack;

        string currentString = "";
        int number = 0;

        for (char ch : s)
        {

            // Build a multi-digit repetition count.
            if (isdigit(static_cast<unsigned char>(ch)))
            {
                number = number * 10 + (ch - '0');
            }

            // Save the current context and start
            // decoding a new nested expression.
            else if (ch == '[')
            {
                countStack.push(number);
                stringStack.push(currentString);

                number = 0;
                currentString = "";
            }

            // Append ordinary characters.
            else if (isalpha(static_cast<unsigned char>(ch)))
            {
                currentString += ch;
            }

            // Decode the current bracketed expression.
            else if (ch == ']')
            {

                int repeatCount = countStack.top();
                countStack.pop();

                string previousString = stringStack.top();
                stringStack.pop();

                string decoded = "";

                for (int i = 0; i < repeatCount; i++)
                {
                    decoded += currentString;
                }

                currentString = previousString + decoded;
            }
        }

        return currentString;
    }
};

int main()
{

    Solution sol;

    vector<string> tests = {
        "3[a]",
        "3[a2[c]]",
        "2[abc]3[cd]ef",
        "10[a]",
        "2[3[a]b]"};

    for (string s : tests)
    {
        cout << s << " -> " << sol.decodeString(s) << endl;
    }

    return 0;
}
