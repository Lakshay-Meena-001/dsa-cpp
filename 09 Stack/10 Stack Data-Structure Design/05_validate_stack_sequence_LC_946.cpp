
#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    bool validateStackSequences(vector<int> &pushed, vector<int> &popped)
    {

        stack<int> st;

        int j = 0;
        int n = pushed.size();

        // Process every element in pushed
        for (int i = 0; i < n; i++)
        {

            // Push current element
            st.push(pushed[i]);

            // Pop whenever stack top matches
            // the next expected popped element
            while (!st.empty() && j < n && st.top() == popped[j])
            {

                st.pop();
                j++;
            }
        }

        // All expected elements must be popped
        return j == n;
    }
};

int main()
{

    Solution solution;

    vector<int> pushed = {1, 2, 3, 4, 5};
    vector<int> popped = {4, 5, 3, 2, 1};

    bool result =
        solution.validateStackSequences(pushed, popped);

    cout << boolalpha << result << endl;

    return 0;
}
