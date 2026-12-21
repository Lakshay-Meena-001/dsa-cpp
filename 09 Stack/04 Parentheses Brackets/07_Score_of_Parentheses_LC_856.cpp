
#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution {
public:

    int scoreOfParentheses(string s) {

        stack<int> st;

        // Initial score for outermost level
        st.push(0);

        for (char ch : s) {

            // Opening bracket: create new level
            if (ch == '(') {

                st.push(0);
            }

            // Closing bracket: calculate current level
            else {

                // Score inside current parentheses
                int v = st.top();
                st.pop();

                // Parent level score
                int parent = st.top();
                st.pop();

                // Calculate current parentheses score
                int currentScore;

                if (v == 0) {

                    // Empty pair: ()
                    currentScore = 1;
                }
                else {

                    // Nested expression: (A) = 2 * A
                    currentScore = 2 * v;
                }

                // Add to parent level
                st.push(parent + currentScore);
            }
        }

        return st.top();
    }
};

int main() {

    Solution obj;

    string s;

    cout << "Enter balanced parentheses: ";
    cin >> s;

    cout << "Score: "
         << obj.scoreOfParentheses(s) << endl;

    return 0;
}
