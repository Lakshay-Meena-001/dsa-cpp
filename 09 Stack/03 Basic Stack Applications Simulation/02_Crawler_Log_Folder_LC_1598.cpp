
#include <bits/stdc++.h>
using namespace std;

int minOperations(vector<string>& logs) {

    // Stack stores the folders we have entered.
    vector<string> st;

    for (string log : logs) {

        if (log == "../") {

            // Move one folder back, if possible.
            if (!st.empty()) {
                st.pop_back();
            }
        }
        else if (log == "./") {

            // Stay in the current folder.
            continue;
        }
        else {

            // Enter the given folder.
            st.push_back(log);
        }
    }

    // Number of folders equals distance from main.
    return st.size();
}

int main() {

    vector<string> logs = {
        "d1/",
        "d2/",
        "../",
        "d21/",
        "./"
    };

    int answer = minOperations(logs);

    cout << "Minimum Operations: " << answer << endl;

    return 0;
}
