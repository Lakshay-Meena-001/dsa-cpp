#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

// BRUTE FORCE: O(n^2)
int totalStrengthBrute(vector<int> &strength)
{
    int n = strength.size();

    long long answer = 0;

    for (int i = 0; i < n; i++)
    {

        long long sum = 0;
        long long minimum = LLONG_MAX;

        for (int j = i; j < n; j++)
        {

            sum += strength[j];

            minimum = min(
                minimum,
                (long long)strength[j]);

            long long contribution =
                (minimum * sum) % MOD;

            answer = (answer + contribution) % MOD;
        }
    }

    return answer;
}

// OPTIMAL: O(n)
int totalStrengthOptimal(vector<int> &strength)
{
    int n = strength.size();

    vector<int> left(n), right(n);

    stack<int> st;

    // Previous strictly smaller element
    for (int i = 0; i < n; i++)
    {

        while (!st.empty() &&
               strength[st.top()] >= strength[i])
        {
            st.pop();
        }

        left[i] = st.empty() ? -1 : st.top();

        st.push(i);
    }

    while (!st.empty())
    {
        st.pop();
    }

    // Next smaller or equal element
    for (int i = n - 1; i >= 0; i--)
    {

        while (!st.empty() &&
               strength[st.top()] > strength[i])
        {
            st.pop();
        }

        right[i] = st.empty() ? n : st.top();

        st.push(i);
    }

    // Normal prefix sum
    vector<long long> prefix(n + 1, 0);

    for (int i = 0; i < n; i++)
    {

        prefix[i + 1] =
            (prefix[i] + strength[i]) % MOD;
    }

    // Prefix sum of prefix sums
    vector<long long> prefix2(n + 2, 0);

    for (int i = 0; i <= n; i++)
    {

        prefix2[i + 1] =
            (prefix2[i] + prefix[i]) % MOD;
    }

    long long answer = 0;

    for (int i = 0; i < n; i++)
    {

        int l = left[i];
        int r = right[i];

        long long leftCount = i - l;
        long long rightCount = r - i;

        // Sum of right-side prefix sums
        long long rightSum =
            (prefix2[r + 1] - prefix2[i + 1] + MOD) % MOD;

        // Sum of left-side prefix sums
        long long leftSum =
            (prefix2[i + 1] - prefix2[l + 1] + MOD) % MOD;

        // Combined sum of all subarrays
        // where strength[i] is the minimum
        long long total =
            (leftCount * rightSum -
             rightCount * leftSum) %
            MOD;

        total = (total + MOD) % MOD;

        long long contribution =
            (strength[i] * total) % MOD;

        answer = (answer + contribution) % MOD;
    }

    return answer;
}

int main()
{

    vector<int> strength = {1, 3, 1, 2};

    cout << "Brute Force: "
         << totalStrengthBrute(strength) << endl;

    cout << "Optimal: "
         << totalStrengthOptimal(strength) << endl;

    return 0;
}