
#include <bits/stdc++.h>
using namespace std;

vector<int> finalPrices(vector<int> &prices)
{
    int n = prices.size();

    // initially har prices ki original price ssame hi hogi
    vector<int> ans = prices;
    stack<int> st; // Stores indices

    for (int i = 0; i < n; i++)
    {

        while (!st.empty() && prices[st.top()] >= prices[i])
        {

            int prevIndex = st.top();
            st.pop();

            ans[prevIndex] = prices[prevIndex] - prices[i];
        }

        st.push(i);
    }

    return ans;
}

int main()
{
    vector<int> prices = {8, 4, 6, 2, 3};

    vector<int> ans = finalPrices(prices);

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;
    return 0;
}
