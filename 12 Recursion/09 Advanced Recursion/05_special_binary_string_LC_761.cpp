
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Solution
{
private:
    // Recursively construct the lexicographically largest
    // special binary string
    string makeLargestSpecial(string s)
    {
        vector<string> parts;

        int balance = 0;
        int start = 0;

        // Identify primitive special components
        for (int i = 0; i < s.length(); i++)
        {
            if (s[i] == '1')
            {
                balance++;
            }
            else
            {
                balance--;
            }

            // A primitive component is complete
            // when its balance becomes zero
            if (balance == 0)
            {
                // Extract the inner special substring
                string inner =
                    s.substr(start + 1, i - start - 1);

                // Recursively optimize the inner substring
                string optimizedInner =
                    makeLargestSpecial(inner);

                // Reconstruct the primitive component
                string component =
                    "1" + optimizedInner + "0";

                parts.push_back(component);

                // Start searching for the next component
                start = i + 1;
            }
        }

        // Place lexicographically larger components first
        sort(parts.begin(), parts.end(), greater<string>());

        // Combine all optimized components
        string result = "";

        for (const string &part : parts)
        {
            result += part;
        }

        return result;
    }

public:
    string makeLargestSpecialPublic(string s)
    {
        return makeLargestSpecial(s);
    }
};

int main()
{
    Solution obj;

    string s = "11011000";

    string result = obj.makeLargestSpecialPublic(s);

    cout << "Largest special string: "
         << result << endl;

    return 0;
}

/*
THEORY

Problem:
LeetCode 761 - Special Binary String

Pattern:
Recursive Decomposition
+ Balance Tracking
+ Greedy Sorting

Special String Conditions:
1. Equal number of 1s and 0s.
2. Every prefix has balance >= 0.
3. Final balance = 0.

Balance:
1 = +1
0 = -1

Recursive State:
makeLargestSpecial(s)

Meaning:
Return the lexicographically largest valid
arrangement of special string s.

Decomposition:
A primitive special component has the form:

1 + inner special string + 0

When balance becomes zero, one complete
primitive component has been identified.

Recursive Transition:
optimizedInner = makeLargestSpecial(inner)

Reconstruction:
component = "1" + optimizedInner + "0"

Greedy Step:
Sort all reconstructed components in
descending lexicographical order.

Final Step:
Concatenate all sorted components.

Dry Run:
Input:
11011000

Outer decomposition:
1 + 101100 + 0

Inner decomposition:
101100 = 10 + 1100

Component 1:
10
Inner = empty
Optimized = 10

Component 2:
1100
Inner = 10
Optimized inner = 10
Reconstructed = 1100

Sort descending:
1100, 10

Concatenate:
110010

Wrap outer component:
1 + 110010 + 0

Answer:
11100100

Time Complexity:
A commonly used upper bound is O(n^2),
accounting for recursive substring processing
and string construction.

Sorting also contributes comparison work.

Auxiliary Space:
O(n^2) upper bound when accounting for
recursive substring and intermediate string
storage.

Recursion depth:
O(n) in the worst case.

Important Observations:
1. Balance zero identifies a complete
   primitive special component.
2. Every primitive component starts with 1
   and ends with 0.
3. The inner substring is also special.
4. Recursively optimize each inner substring.
5. Sort the optimized components descending.
6. Concatenate the sorted components.
7. Greedy ordering is applied after recursion.

Interview Follow-ups:
1. Why does balance zero identify a component?
2. Why do we remove the first and last characters?
3. Why is the inner substring also special?
4. Why sort in descending order?
5. Why can't we simply sort individual bits?
6. What is the connection with balanced parentheses?
*/
