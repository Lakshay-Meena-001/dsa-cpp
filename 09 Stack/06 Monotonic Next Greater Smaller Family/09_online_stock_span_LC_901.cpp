#include <bits/stdc++.h>
using namespace std;

class StockSpanner
{
private:

    stack<pair<int, int>> st;

public:
    StockSpanner()
    {
        // Initially stack empty hai.
    }

    int next(int price)
    {
        int currentSpan = 1;

        // Smaller ya equal previous prices ko remove karo.
        while (!st.empty() && st.top().first <= price)
        {
            currentSpan += st.top().second;
            st.pop();
        }

        // Current price aur uska span store karo.
        st.push({price, currentSpan});

        return currentSpan;
    }
};

int main()
{
    StockSpanner stock;

    vector<int> prices = {100, 80, 60, 70, 60, 75, 85};

    for (int price : prices)
    {
        cout << stock.next(price) << " ";
    }

    cout << endl;

    return 0;
}
