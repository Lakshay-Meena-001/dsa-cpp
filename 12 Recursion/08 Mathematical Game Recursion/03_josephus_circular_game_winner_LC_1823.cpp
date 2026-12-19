
#include <iostream>
using namespace std;

class Solution
{
private:
    // Returns the 0-based index of the survivor.
    int josephus(int n, int k)
    {
        // Base case:
        // If only one friend remains, index is 0.
        if (n == 1)
        {
            return 0;
        }

        // Solve the smaller problem and map its
        // survivor position back to the current circle.
        return (josephus(n - 1, k) + k) % n;
    }

public:
    int findTheWinner(int n, int k)
    {
        // Convert 0-based answer to 1-based friend number.
        return josephus(n, k) + 1;
    }
};

int main()
{
    Solution solution;

    int n, k;

    cout << "Enter number of friends: ";
    cin >> n;

    cout << "Enter counting number k: ";
    cin >> k;

    if (n < 1 || k < 1)
    {
        cout << "Invalid input.\n";
        return 0;
    }

    cout << "Winner: "
         << solution.findTheWinner(n, k) << '\n';

    return 0;
}

/*
THEORY: JOSEPHUS PROBLEM (LC 1823)

1. Problem:
   n friends sit in a circle.
   Every k-th friend is eliminated.
   Find the final survivor.

2. Mathematical state:
   J(n, k) = 0-based index of the survivor.

3. Base case:
   J(1, k) = 0

4. Recurrence:
   J(n, k) = (J(n-1, k) + k) % n

5. Why add k?
   After eliminating the k-th friend,
   counting restarts from the next friend.
   The reduced circle's index 0 maps to
   the original circle's index k % n.

6. Index conversion:
   LeetCode uses 1-based friend numbers.
   Final answer = J(n, k) + 1

7. Complexity:
   Time:  O(n)
   Space: O(n) recursive call stack.

8. Core recursion lessons:
   - Mathematical decomposition.
   - State reduction from n to n-1.
   - Circular index mapping.
   - Modulo arithmetic.
   - Recursive faith.
*/
