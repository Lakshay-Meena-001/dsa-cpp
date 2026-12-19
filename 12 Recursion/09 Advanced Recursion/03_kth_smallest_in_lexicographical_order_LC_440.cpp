
#include <iostream>
#include <algorithm>
using namespace std;

class Solution
{
private:
    // Count how many numbers exist under a prefix
    long long countSteps(long long prefix, long long n)
    {
        long long steps = 0;

        long long first = prefix;
        long long next = prefix + 1;

        // Expand the prefix interval level by level
        while (first <= n)
        {
            steps += min(n + 1, next) - first;

            first *= 10;
            next *= 10;
        }

        return steps;
    }

public:
    int findKthNumber(int n, int k)
    {
        long long current = 1;

        // We are already positioned at number 1
        k--;

        while (k > 0)
        {
            // Count all numbers under current prefix
            long long steps = countSteps(current, n);

            if (steps <= k)
            {
                // Skip the complete current subtree
                current++;
                k -= steps;
            }
            else
            {
                // Target exists inside current subtree
                // Move to the first child
                current *= 10;
                k--;
            }
        }

        return (int)current;
    }
};

int main()
{
    Solution obj;

    int n = 13;
    int k = 2;

    int result = obj.findKthNumber(n, k);

    cout << "K-th lexicographical number: "
         << result << endl;

    return 0;
}

/*
THEORY

Problem:
LeetCode 440 - K-th Smallest in Lexicographical Order

Pattern:
Lexicographical Trie + Mathematical Counting
+ Search-Space Reduction

Core Idea:
Do not generate every number.
Count the number of nodes under a prefix.
Skip complete subtrees when the target is beyond them.

Counting Function:
countSteps(prefix, n)

State:
first = prefix
next = prefix + 1

At each digit level:
steps += min(n + 1, next) - first

Then:
first *= 10
next *= 10

Main Algorithm:
1. Start from current = 1.
2. Decrement k because 1 is already visited.
3. Count the nodes under current.
4. If steps <= k:
   Skip the entire subtree.
   Move to current + 1.
   Subtract steps from k.
5. Otherwise:
   Move to current * 10.
   Decrement k.
6. When k becomes 0, current is the answer.

Dry Run:
n = 13, k = 2

Initial:
current = 1
k = 1

countSteps(1, 13) = 5

Since 5 > 1:
current = 10
k = 0

Answer = 10

Time Complexity:
O(log^2 n)

The counting function takes O(log n).
The outer traversal takes O(log n) iterations.

Auxiliary Space:
O(1)

Important Observations:
1. Lexicographical numbers form a prefix tree.
2. Every prefix represents a subtree.
3. We can count a subtree without visiting its nodes.
4. If the target is outside a subtree, skip it entirely.
5. long long prevents overflow in boundary calculations.
6. This is an optimized traversal, not full DFS.

Interview Follow-ups:
1. Why is the interval [prefix, prefix + 1) useful?
2. Why do we use min(n + 1, next)?
3. Why do we decrement k when moving to a child?
4. Why is current incremented when skipping a subtree?
5. Why is this faster than generating and sorting all numbers?
*/
