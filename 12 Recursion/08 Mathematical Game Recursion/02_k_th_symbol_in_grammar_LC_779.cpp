
#include <iostream>
using namespace std;

class Solution
{
public:
    int kthGrammar(int n, int k)
    {
        // Base case:
        // Row 1 contains only one symbol: 0.
        if (n == 1)
        {
            return 0;
        }

        // Find the parent position.
        // Two children belong to each parent.
        int parentPosition = (k + 1) / 2;

        // Recursively find the parent's value.
        int parent = kthGrammar(n - 1, parentPosition);

        // Odd position means left child.
        // Left child is always equal to its parent.
        if (k % 2 == 1)
        {
            return parent;
        }

        // Even position means right child.
        // Right child is always opposite to its parent.
        return 1 - parent;
    }
};

int main()
{
    Solution solution;

    int n, k;

    cout << "Enter row n: ";
    cin >> n;

    cout << "Enter position k: ";
    cin >> k;

    cout << "K-th symbol: "
         << solution.kthGrammar(n, k) << '\n';

    return 0;
}

/*
THEORY: K-TH SYMBOL IN GRAMMAR (LC 779)

1. Grammar rules:
   0 -> 01
   1 -> 10

2. Parent-child relationship:
   Left child  = Parent
   Right child = 1 - Parent

3. Position relationship (1-based indexing):
   Parent position = (k + 1) / 2

4. Recursive definition:
   kthGrammar(n, k) returns the symbol at
   position k in row n.

5. Base case:
   n == 1 -> return 0

6. Recursive steps:
   a. Find parent position.
   b. Recursively find parent value.
   c. If k is odd, return parent.
   d. If k is even, return 1 - parent.

7. Complexity:
   Time:  O(n)
   Space: O(n) recursive call stack.

8. Core recursion lessons:
   - Parent-child mathematical relationship.
   - State reduction.
   - Recursive faith.
   - Work after recursive call.
   - Avoid generating the entire sequence.
*/
