#include <bits/stdc++.h>
using namespace std;

// Helper function: LCM using GCD
long long getLCM(long long a, long long b)
{

    long long g = gcd(a, b);

    return (a / g) * b;
}

// Approach 1: Brute Force
vector<long long> replaceNonCoprimesBrute(vector<int> &nums)
{

    vector<long long> arr(nums.begin(), nums.end());

    bool merged = true;

    while (merged)
    {

        merged = false;

        vector<long long> nextArr;

        int n = arr.size();

        for (int i = 0; i < n; i++)
        {

            // No next element: keep current.
            if (i == n - 1)
            {
                nextArr.push_back(arr[i]);
                continue;
            }

            // Check adjacent pair.
            if (gcd(arr[i], arr[i + 1]) > 1)
            {

                long long mergedValue =
                    getLCM(arr[i], arr[i + 1]);

                nextArr.push_back(mergedValue);

                // Both elements have been consumed.
                i++;

                merged = true;
            }
            else
            {
                nextArr.push_back(arr[i]);
            }
        }

        arr = nextArr;
    }

    return arr;
}

// Approach 2: Optimal Stack
vector<long long> replaceNonCoprimesStack(vector<int> &nums)
{

    vector<long long> st;

    for (int num : nums)
    {

        long long current = num;

        // Keep merging with previous elements
        // until they become coprime.
        while (!st.empty() &&
               gcd(st.back(), current) > 1)
        {

            current = getLCM(st.back(), current);

            st.pop_back();
        }

        // Push the final merged value.
        st.push_back(current);
    }

    return st;
}

int main()
{

    vector<int> nums = {6, 4, 3, 2, 7, 6, 2};

    vector<long long> brute =
        replaceNonCoprimesBrute(nums);

    vector<long long> optimal =
        replaceNonCoprimesStack(nums);

    cout << "Brute Force: ";

    for (long long x : brute)
    {
        cout << x << " ";
    }

    cout << "\nStack: ";

    for (long long x : optimal)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}