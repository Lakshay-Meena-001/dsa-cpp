#include <bits/stdc++.h>
using namespace std;

// Approach 1: Brute Force
vector<int> bruteForce(vector<int> &nums, int k)
{

    vector<int> current;
    vector<int> answer;

    function<void(int)> generate = [&](int index)
    {
        if (current.size() == k)
        {

            if (answer.empty() ||
                current < answer)
            {
                answer = current;
            }

            return;
        }

        if (index == nums.size())
        {
            return;
        }

        // Not enough elements remaining.
        if (current.size() +
                (nums.size() - index) <
            k)
        {
            return;
        }

        // Include current element.
        current.push_back(nums[index]);
        generate(index + 1);
        current.pop_back();

        // Exclude current element.
        generate(index + 1);
    };

    generate(0);

    return answer;
}

// Approach 2: Monotonic Stack
vector<int> mostCompetitive(vector<int> &nums, int k)
{

    int n = nums.size();

    vector<int> st;

    for (int i = 0; i < n; i++)
    {

        // Remove larger elements if enough elements
        // remain to construct a subsequence of size k.
        while (!st.empty() &&
               st.back() > nums[i] &&
               st.size() - 1 + (n - i) >= k)
        {

            st.pop_back();
        }

        // Do not store more than k elements.
        if (st.size() < k)
        {
            st.push_back(nums[i]);
        }
    }

    return st;
}

int main()
{

    vector<int> nums = {3, 5, 2, 6};
    int k = 2;

    vector<int> brute = bruteForce(nums, k);
    vector<int> optimal = mostCompetitive(nums, k);

    cout << "Brute: ";

    for (int x : brute)
    {
        cout << x << " ";
    }

    cout << "\nOptimal: ";

    for (int x : optimal)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}