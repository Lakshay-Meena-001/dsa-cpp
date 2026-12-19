
#include <iostream>
using namespace std;

class Solution
{
private:
    // Find the k-th bit in the n-th recursive string
    int solve(int n, long long k)
    {
        // Base case:
        // S1 = "0"
        if (n == 1)
        {
            return 0;
        }

        // Middle position of the current string
        long long mid = 1LL << (n - 1);

        // Case 1:
        // If k is the middle position,
        // the middle bit is always 1
        if (k == mid)
        {
            return 1;
        }

        // Case 2:
        // If k is in the left half,
        // the left half is S(n - 1)
        if (k < mid)
        {
            return solve(n - 1, k);
        }

        // Case 3:
        // If k is in the right half,
        // map it to its mirrored position
        long long mirroredPosition = (1LL << n) - k;

        // Right half is reverse(invert(S(n - 1)))
        // So invert the recursively obtained bit
        return 1 - solve(n - 1, mirroredPosition);
    }

public:
    char findKthBit(int n, int k)
    {
        int bit = solve(n, k);

        return char('0' + bit);
    }
};

int main()
{
    Solution obj;

    int n = 3;
    int k = 6;

    char result = obj.findKthBit(n, k);

    cout << "N: " << n << endl;
    cout << "K: " << k << endl;
    cout << "K-th bit: " << result << endl;

    return 0;
}

/*
THEORY

Problem:
LeetCode 1545 - Find Kth Bit in Nth Binary String

Pattern:
Recursive String Transformation
+ Symmetry
+ Mathematical Position Mapping

String Definition:
S1 = "0"

Sn = S(n-1) + "1" + reverse(invert(S(n-1)))

Length:
L(n) = 2^n - 1

Middle Position:
mid = 2^(n-1)

Recursive State:
solve(n, k)

Meaning:
Return the bit at 1-indexed position k in string Sn.

Base Case:
If n == 1:
Return 0 because S1 = "0".

Case 1: k == mid
Return 1 because the middle bit is always 1.

Case 2: k < mid
Left half is S(n-1).
Return solve(n-1, k).

Case 3: k > mid
Right half is reverse(invert(S(n-1))).

Mirrored Position:
k' = 2^n - k

Return:
1 - solve(n-1, k')

Dry Run:
n = 3, k = 6

Call 1:
solve(3, 6)

mid = 2^2 = 4

Since 6 > 4:
mirroredPosition = 2^3 - 6 = 2

Call:
solve(2, 2)

Call 2:
mid = 2^1 = 2

Since k == mid:
Return 1.

Return Journey:
solve(3, 6) = 1 - 1
            = 0

Final Answer:
0

Time Complexity:
O(n)

Each recursive call reduces n by one.
Maximum recursive calls are proportional to n.

Auxiliary Space:
O(n)

The recursion stack contains at most O(n) calls.

Output Space:
O(1)

No complete recursive string is constructed.

Important Observations:
1. Length of Sn is 2^n - 1.
2. Middle position is 2^(n-1).
3. Middle bit is always 1.
4. Left half is S(n-1).
5. Right half is reverse(invert(S(n-1))).
6. Reverse maps position k to 2^n - k.
7. Invert changes bit b to 1 - b.
8. We only calculate the required bit.

Interview Follow-ups:
1. Why is the middle position 2^(n-1)?
2. How is the mirrored position derived?
3. Why do we invert the returned bit?
4. Why is complete string construction unnecessary?
5. Can this solution be implemented iteratively?
6. What is the difference between reverse and invert?
*/
