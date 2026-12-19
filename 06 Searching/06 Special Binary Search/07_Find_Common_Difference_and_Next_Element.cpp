
/*
Question:
Given an Arithmetic Progression, find its common difference
and calculate the next expected element.

Input:
arr = [2, 5, 8, 11]

Output:
Common Difference = 3
Next Element = 14

Approach:
Find difference between the first two elements.
Add this difference to the last element.
*/

#include <iostream>
#include <vector>
using namespace std;

void findNextElement(vector<int> &arr)
{
    int n = arr.size();

    if (n < 2)
    {
        cout << "At least two elements required";
        return;
    }

    int difference = arr[1] - arr[0];
    int nextElement = arr[n - 1] + difference;

    cout << "Common Difference = " << difference << endl;
    cout << "Next Element = " << nextElement << endl;
}

int main()
{
    vector<int> arr = {2, 5, 8, 11};

    findNextElement(arr);

    return 0;
}

/*
Pattern Used:
Arithmetic Progression / Constant Difference.

Step-by-Step Algorithm:
1. Check that at least two elements exist.
2. Calculate difference = arr[1] - arr[0].
3. Calculate nextElement = arr[n-1] + difference.
4. Print both values.

Dry Run:
arr = [2, 5, 8, 11]

difference = 5 - 2 = 3
last element = 11
nextElement = 11 + 3 = 14

Time Complexity: O(1)
Space Complexity: O(1)

Important:
- At least two elements are required.
- This assumes the input is a valid AP.
- Difference can be positive, negative or zero.
- Large values may cause integer overflow.

Learning:
AP mein consecutive elements ka difference constant hota hai.
Next element = Last Element + Common Difference.
*/
