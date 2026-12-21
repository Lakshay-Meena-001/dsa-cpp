
#include <iostream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:

    string minRemoveToMakeValid(string s) {

        stack<int> st;

        int n = s.length();

        // Track indices of invalid brackets
        vector<bool> remove(n, false);

        // Step 1: Find unmatched brackets
        for (int i = 0; i < n; i++) {

            if (s[i] == '(') {

                // Store opening bracket index
                st.push(i);
            }

            else if (s[i] == ')') {

                if (st.empty()) {

                    // Unmatched closing bracket
                    remove[i] = true;
                }

                else {

                    // Match with latest opening bracket
                    st.pop();
                }
            }
        }

        // Step 2: Remaining opening brackets are invalid
        while (!st.empty()) {

            remove[st.top()] = true;
            st.pop();
        }

        // Step 3: Build valid string
        string result = "";

        for (int i = 0; i < n; i++) {

            if (!remove[i]) {
                result += s[i];
            }
        }

        return result;
    }
};

int main() {

    Solution obj;

    string s;

    cout << "Enter string: ";
    getline(cin, s);

    cout << "Valid string: "
         << obj.minRemoveToMakeValid(s) << endl;

    return 0;
}
