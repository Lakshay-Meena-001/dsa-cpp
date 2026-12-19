
/*
Question:
Given an array of integers, calculate the sum of all
array elements using recursion.

Input:
arr = {10, 20, 30, 40, 50}

Output:
Sum of array elements: 150

Approach:
1. Start from index 0.
2. Add the current element to the sum of the remaining array.
3. Recursively move to the next index.
4. When index reaches array size, return 0.
5. Propagate the sum through recursive returns.
*/

#include <iostream>
#include <vector>
using namespace std;


// Function to calculate sum of array elements
int arraySum(vector<int>& arr, int index)
{
    // Base Case: All elements have been processed
    if (index == arr.size())
    {
        return 0;
    }

    // Recursive Call: Calculate sum of remaining elements
    int remainingSum = arraySum(arr, index + 1);

    // Return current element + remaining array sum
    return arr[index] + remainingSum;
}


int main()
{
    vector<int> arr = {10, 20, 30, 40, 50};

    // Initial Recursive Call
    int result = arraySum(arr, 0);

    // Print the final sum
    cout << "Sum of array elements: " << result << endl;

    return 0;
}


/*
THEORY

Pattern Used:
1. Linear Recursion
2. Index as State
3. Remaining Array
4. Return Propagation
5. Recursive Accumulation

Dry Run:

arr = {10, 20, 30, 40, 50}

Initial Call:
arraySum(arr, 0)

Call Flow:

arraySum(0)
= 10 + arraySum(1)

arraySum(1)
= 20 + arraySum(2)

arraySum(2)
= 30 + arraySum(3)

arraySum(3)
= 40 + arraySum(4)

arraySum(4)
= 50 + arraySum(5)

arraySum(5)
= 0

Base Case Reached!


Return Journey:

arraySum(4) = 50 + 0
            = 50

arraySum(3) = 40 + 50
            = 90

arraySum(2) = 30 + 90
            = 120

arraySum(1) = 20 + 120
            = 140

arraySum(0) = 10 + 140
            = 150


Final Answer:
150


Important Observations:

1. Every recursive call handles one element.

2. The base case returns 0 because no elements
   remain to contribute to the sum.

3. The current element is added to the result
   returned by the recursive call.

4. The result is built during the return journey.

5. The original array is not modified.

6. Empty array returns 0.

7. Be careful about integer overflow if the sum
   exceeds the range of int. Use long long when
   the problem constraints require it.


Time Complexity:
O(N)

Every array element is visited exactly once.

Auxiliary Space Complexity:
O(N)

There are N recursive calls plus one base-case call.

Array Modification:
No. Original array remains unchanged.

*/
