
#include <bits/stdc++.h>
using namespace std;

string removeDuplicates(string s, int k)
{

    // Each entry stores: {character, frequency}
    stack<pair<char, int>> st;

    for (char ch : s)
    {
        // Empty stack or different character.
        if (st.empty() || st.top().first != ch)
        {
            st.push({ch, 1});
        }
        else
        {
            // Same character: increase frequency.
            st.top().second++;

            // Remove the group when frequency reaches k.
            if (st.top().second == k)
            {
                st.pop();
            }
        }
    }

    // Reconstruct the final string.
    string result = "";

    while (!st.empty())
    {

        int frequency = st.top().second;
        char ch = st.top().first;

        // Restore all remaining occurrences.
        result.append(frequency, ch);

        st.pop();
    }

    // Stack was LIFO, so reverse the result.
    reverse(result.begin(), result.end());

    return result;
}

int main()
{

    string s = "deeedbbcccbdaa";
    int k = 3;

    string answer = removeDuplicates(s, k);

    cout << "Original String: " << s << endl;
    cout << "After Removing Duplicates: " << answer << endl;

    return 0;
}
