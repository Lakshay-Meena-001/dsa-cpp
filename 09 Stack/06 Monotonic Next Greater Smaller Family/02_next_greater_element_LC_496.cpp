
#include <bits/stdc++.h>
using namespace std;

vector<int> nextGreaterElement(vector<int> &nums1, vector<int> &nums2)
{

    stack<int> st;
    unordered_map<int, int> nge;

    // Step 1: Calculate NGE for every element of nums2
    for (int num : nums2)
    {

        while (!st.empty() && st.top() < num)
        {

            nge[st.top()] = num;
            st.pop();
        }

        st.push(num);
    }

    // Step 2: Build answers for nums1
    vector<int> ans;

    for (int num : nums1)
    {

        if (nge.find(num) != nge.end())
        {
            ans.push_back(nge[num]);
        }
        else
        {
            ans.push_back(-1);
        }
    }

    return ans;
}

int main()
{

    vector<int> nums1 = {4, 1, 2};
    vector<int> nums2 = {1, 3, 4, 2};

    vector<int> ans = nextGreaterElement(nums1, nums2);

    cout << "Next Greater Elements: ";

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
