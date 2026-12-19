
#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    vector<int> ans;
    int n;

    // Recursive DFS
    void dfs(int current)
    {
        // Visit the current number first
        ans.push_back(current);

        // Generate children by appending digits 0 to 9
        for (int digit = 0; digit <= 9; digit++)
        {
            int next = current * 10 + digit;

            // Prune invalid branches
            if (next > n)
            {
                break;
            }

            // Explore the child recursively
            dfs(next);
        }
    }

public:
    vector<int> lexicalOrder(int limit)
    {
        n = limit;
        ans.clear();

        // Start from root numbers 1 to 9
        for (int start = 1; start <= 9; start++)
        {
            if (start > n)
            {
                break;
            }

            dfs(start);
        }

        return ans;
    }
};

int main()
{
    Solution obj;

    int n = 13;

    vector<int> result = obj.lexicalOrder(n);

    cout << "Lexicographical order: ";

    for (int num : result)
    {
        cout << num << " ";
    }

    cout << endl;

    return 0;
}

/*
THEORY

Problem:
LeetCode 386 - Lexicographical Numbers

Pattern:
Recursive DFS + Preorder Traversal + Pruning

Recursive State:
dfs(current)

Meaning:
Explore the lexicographical subtree rooted at current.

Base Case / Pruning:
If current * 10 + digit > n,
the generated child is invalid and is not explored.

Recursive Transition:
next = current * 10 + digit

Explore valid children in ascending digit order.

Traversal:
Preorder DFS:
1. Visit current.
2. Explore child 0.
3. Explore child 1.
4. ...
5. Explore child 9.

Starting Roots:
1, 2, 3, ..., 9

Dry Run:
n = 13

Start dfs(1):
Visit 1.
Explore 10:
    Visit 10.
    Explore its children:
        100 > 13, stop.
Return to 1.

Explore 11:
    Visit 11.
    Its children exceed 13.
Return.

Explore 12:
    Visit 12.
Return.

Explore 13:
    Visit 13.
Return.

Explore 14:
    14 > 13, stop.

Next root: 2, then 3, ..., 9.

Output:
1 10 11 12 13 2 3 4 5 6 7 8 9

Time Complexity:
O(n)

Every number from 1 to n is visited exactly once.
Each visited number performs at most 10 digit checks.

Auxiliary Space:
O(log10(n)) recursion stack.

Output Space:
O(n)

Important Observations:
1. Lexicographical order is not numerical sorting.
2. Appending digits creates the recursive tree.
3. Preorder DFS produces the required order.
4. Ascending digit exploration preserves lexicographical order.
5. Pruning avoids exploring numbers greater than n.
6. Every number is generated exactly once.

Interview Follow-ups:
1. Why does preorder DFS produce lexicographical order?
2. Why do we start from 1 to 9?
3. Why do we explore digits from 0 to 9?
4. Can this problem be solved iteratively?
5. What is the difference between this traversal
   and ordinary numerical DFS?
*/
