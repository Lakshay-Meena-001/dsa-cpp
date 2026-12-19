
/*
Question:
Nearly sorted array mein target ka index find karo.
Target absent ho toh -1 return karo.

Input:
arr = [2, 1, 3, 5, 4]
target = 5

Output:
3

Approach:
Linear Search - har element ko target se compare karo.
Array nearly sorted hai, lekin Linear Search ko
sorting ya displacement ki information nahi chahiye.
*/

#include <iostream>
#include <vector>
using namespace std;

int linearSearch(vector<int> &arr, int target)
{
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] == target)
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {2, 1, 3, 5, 4};
    int target = 5;

    cout << linearSearch(arr, target);

    return 0;
}

/*
Pattern Used:
Linear Search.

Step-by-Step Algorithm:
1. Start from index 0.
2. Compare current element with target.
3. If equal, return current index.
4. Otherwise, move to the next index.
5. If the loop finishes, return -1.

Dry Run:
arr = [2, 1, 3, 5, 4]
target = 5

i = 0: arr[0] = 2 != 5
i = 1: arr[1] = 1 != 5
i = 2: arr[2] = 3 != 5
i = 3: arr[3] = 5 == 5

Target found. Return 3.

Time Complexity:
Best Case: O(1)
Worst Case: O(n)

Space Complexity: O(1)

Important:
- Empty array returns -1.
- Missing target returns -1.
- Duplicate elements hone par first occurrence return hogi.

Learning:
Linear Search works on sorted, unsorted and nearly
sorted arrays. It does not depend on element ordering.
*/
