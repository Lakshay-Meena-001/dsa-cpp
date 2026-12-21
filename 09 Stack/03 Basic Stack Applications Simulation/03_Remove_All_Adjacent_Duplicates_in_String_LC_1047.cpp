
#include <bits/stdc++.h>
using namespace std;

string removeDuplicates(string s) {

    // String ko stack ki tarah use karenge.
    string st;

    for (char ch : s) {

        // Agar stack empty hai, character add karo.
        if (st.empty()) {
            st.push_back(ch);
        }

        // Agar current character aur top same hain,
        // toh dono adjacent duplicates cancel ho jayenge.
        else if (st.back() == ch) {
            st.pop_back();
        }

        // Otherwise current character add karo.
        else {
            st.push_back(ch);
        }
    }

    return st;
}

int main() {

    string s = "abbaca";

    string result = removeDuplicates(s);

    cout << "Original String: " << s << endl;
    cout << "After Removing Duplicates: " << result << endl;

    return 0;
}
