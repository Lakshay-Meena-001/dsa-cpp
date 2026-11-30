
/*
00_Find_Peak_Element_Linear_Search.cpp

Question:
Array mein koi ek peak element find karo.
Peak apne existing neighbours se strictly greater hona chahiye.

Input:
arr = [1, 3, 5, 4, 2]

Output:
2
*/

#include <iostream>
#include <vector>
using namespace std;

int findPeak(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        // Check whether left neighbour is smaller
        bool leftSmaller = (i == 0 || arr[i] > arr[i - 1]);

        // Check whether right neighbour is smaller
        bool rightSmaller = (i == n - 1 || arr[i] > arr[i + 1]);

        if (leftSmaller && rightSmaller)
        {
            return i;
        }
    }

    return -1;
}

int main()
{
    vector<int> arr = {1, 3, 5, 4, 2};

    cout << findPeak(arr);

    return 0;
}

/*
Pattern Used:
Linear Search + Local Peak Condition.

Step-by-Step Algorithm:
1. Array ke har index par iterate karo.
2. Check karo ki left neighbour exist karta hai ya nahi.
3. Agar exist karta hai, current element usse greater hona chahiye.
4. Right neighbour ke liye bhi same check karo.
5. Dono conditions true hain toh current index return karo.
6. Agar koi peak nahi mila toh -1 return karo.

Dry Run:

arr = [1, 3, 5, 4, 2]

Iteration 1:
i = 0
arr[i] = 1

Left neighbour nahi hai.
Right neighbour = 3

1 > 3 is false.
Peak nahi hai.

Iteration 2:
i = 1
arr[i] = 3

Left neighbour = 1
Right neighbour = 5

3 > 1 is true.
3 > 5 is false.

Peak nahi hai.

Iteration 3:
i = 2
arr[i] = 5

Left neighbour = 3
Right neighbour = 4

5 > 3 is true.
5 > 4 is true.

Peak found.
Return index = 2.

Time Complexity: O(n)
Space Complexity: O(1)
*/
