
#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    // Remove a specific adjacent pair and calculate its score
    pair<string, int> removePair(string s, char first, char second, int points)
    {

        string st;
        int score = 0;

        for (char ch : s)
        {

            // Check whether current character completes our target pair
            if (!st.empty() && st.back() == first && ch == second)
            {

                st.pop_back();
                score += points;
            }
            else
            {
                st.push_back(ch);
            }
        }

        return {st, score};
    }

public:
    int maximumGain(string s, int x, int y)
    {

        int totalScore = 0;

        // Remove the higher-scoring pair first
        if (x >= y)
        {

            // First remove "ab"
            auto result1 = removePair(s, 'a', 'b', x);

            s = result1.first;
            totalScore += result1.second;

            // Then remove "ba"
            auto result2 = removePair(s, 'b', 'a', y);

            totalScore += result2.second;
        }
        else
        {

            // First remove "ba"
            auto result1 = removePair(s, 'b', 'a', y);

            s = result1.first;
            totalScore += result1.second;

            // Then remove "ab"
            auto result2 = removePair(s, 'a', 'b', x);

            totalScore += result2.second;
        }

        return totalScore;
    }
};

int main()
{

    Solution sol;

    string s = "baba";
    int x = 3;
    int y = 8;

    cout << sol.maximumGain(s, x, y) << endl;

    return 0;
}
