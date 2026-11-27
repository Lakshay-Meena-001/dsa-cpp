
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem:
33_Add_To_Array_Form_Of_Integer_LC_989.cpp

Pattern:
Array + Math + Carry Simulation

Approach:
1. Start addition from the last digit of the array.
2. Extract the last digit of k using k % 10.
3. Add both digits and carry.
4. Store sum % 10 in the result.
5. Update carry using sum / 10.
6. Reverse the result to get the correct order.

Core Formula:
sum = digitFromNum + digitFromK + carry

digit = sum % 10
carry = sum / 10

Time Complexity:
O(n + log k)

Auxiliary Space:
O(n + log k), for the result vector.

Learning:
1. Digit Extraction
2. Carry Simulation
3. Array Traversal
4. Reverse Operation
*/

vector<int> addToArrayForm(const vector<int> &num, int k)
{
    int i = num.size() - 1;
    int carry = 0;

    vector<int> result;

    while (i >= 0 || k > 0 || carry > 0)
    {
        int digitFromNum = 0;

        if (i >= 0)
        {
            digitFromNum = num[i];
        }

        int digitFromK = k % 10;

        int sum = digitFromNum + digitFromK + carry;

        result.push_back(sum % 10);

        carry = sum / 10;

        k /= 10;
        i--;
    }

    reverse(result.begin(), result.end());

    return result;
}

/*
Example:

Input:
num = [2, 7, 4]
k = 58

Output:
[3, 3, 2]

Explanation:

274 + 58 = 332


Dry Run:

num = [2, 7, 4]
k = 58
carry = 0

Iteration 1:

digitFromNum = 4
digitFromK = 58 % 10 = 8

sum = 4 + 8 + 0 = 12

digit = 12 % 10 = 2
carry = 12 / 10 = 1

result = [2]
k = 5
i = 1

Iteration 2:

digitFromNum = 7
digitFromK = 5 % 10 = 5

sum = 7 + 5 + 1 = 13

digit = 13 % 10 = 3
carry = 13 / 10 = 1

result = [2, 3]
k = 0
i = 0

Iteration 3:

digitFromNum = 2
digitFromK = 0

sum = 2 + 0 + 1 = 3

digit = 3
carry = 0

result = [2, 3, 3]
i = -1

Loop ends.

Reverse:

[2, 3, 3] -> [3, 3, 2]

Final Answer:
[3, 3, 2]


Pattern Recognition:

Use this approach when:
1. A large number is represented as an array of digits.
2. We need to perform arithmetic without converting
   the complete array into an integer.
3. Addition requires digit-by-digit carry handling.

Fast Recall:

Last digit of k:
k % 10

Remove last digit:
k /= 10

Current digit:
sum % 10

Carry:
sum / 10

Process from RIGHT to LEFT.


Complexity Analysis:

Let n = number of digits in num.
Let d = number of digits in k.

Time Complexity:
O(n + d) = O(n + log k)

Auxiliary Space:
O(n + log k), for the result vector.

Reverse operation:
O(n + log k)


Edge Cases:

1. k = 0.
2. num = [0].
3. Addition without carry.
4. Carry propagates through multiple digits.
5. Addition creates an extra leading digit.
6. k has more digits than num.
7. num has more digits than k.


Common Mistakes:

1. Processing digits from left to right.
2. Forgetting to include carry in the sum.
3. Forgetting to update k using k /= 10.
4. Forgetting the remaining carry.
5. Ignoring the possibility of different number lengths.
6. Repeatedly inserting at the beginning of a vector.


Revision Notes:

1. Start from the last index of num.
2. Extract the last digit of k.
3. Add both digits and carry.
4. Store the remainder.
5. Update carry and remove the processed digit from k.
6. Continue until all digits and carry are processed.
7. Reverse the result.

Important:
We process digits from right to left because
addition carry always moves towards the left.

Using push_back followed by reverse is more efficient
than repeatedly inserting elements at the beginning.
*/

int main()
{
    vector<int> num = {2, 7, 4};
    int k = 58;

    vector<int> result = addToArrayForm(num, k);

    for (int digit : result)
    {
        cout << digit << " ";
    }

    cout << '\n';

    return 0;
}
