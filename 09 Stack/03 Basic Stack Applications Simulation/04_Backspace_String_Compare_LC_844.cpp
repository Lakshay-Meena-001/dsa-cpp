
#include <bits/stdc++.h>
using namespace std;

// Simulates typing and backspace operations.
string buildString(string s) {

    // String works as a stack.
    string st;

    for (char ch : s) {

        if (ch == '#') {

            // Backspace: remove last character if available.
            if (!st.empty()) {
                st.pop_back();
            }
        }
        else {

            // Normal character: type it.
            st.push_back(ch);
        }
    }

    return st;
}

bool backspaceCompare(string s, string t) {

    // Process both strings independently.
    string finalS = buildString(s);
    string finalT = buildString(t);

    // Compare the resulting strings.
    return finalS == finalT;
}

int main() {

    string s = "ab#c";
    string t = "ad#c";

    bool result = backspaceCompare(s, t);

    cout << boolalpha;
    cout << "String S after backspace: " << buildString(s) << endl;
    cout << "String T after backspace: " << buildString(t) << endl;
    cout << "Are both strings equal? " << result << endl;

    return 0;
}
