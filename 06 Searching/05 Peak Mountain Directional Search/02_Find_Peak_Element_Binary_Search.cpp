
/*
02_Find_Peak_Element_Binary_Search.cpp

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
    int low = 0;
    int high = arr.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        // Uphill direction: peak right side mein milega
        if (arr[mid] < arr[mid + 1])
        {
            low = mid + 1;
        }
        // Downhill direction: peak mid ya left side mein hai
        else
        {
            high = mid;
        }
    }

    return low;
}

int main()
{
    vector<int> arr = {1, 3, 5, 4, 2};

    cout << findPeak(arr);

    return 0;
}

/*
Pattern Used:
Binary Search on Peak / Directional Search.

Step-by-Step Algorithm:
1. Initialize low = 0 and high = n - 1.
2. Run loop while low < high.
3. Calculate mid.
4. Compare arr[mid] with arr[mid + 1].
5. If arr[mid] < arr[mid + 1]:
   - Array is increasing towards right.
   - Move low = mid + 1.
6. Otherwise:
   - Peak is at mid or somewhere on the left.
   - Move high = mid.
7. When low == high, return low.

Dry Run:

arr = [1, 3, 5, 4, 2]

Initial:
low = 0
high = 4

Iteration 1:
mid = 0 + (4 - 0) / 2
mid = 2

arr[mid] = 5
arr[mid + 1] = 4

5 > 4

We are moving downhill.
Peak can be at mid or left.

high = mid = 2

Now:
low = 0
high = 2

Iteration 2:
mid = 0 + (2 - 0) / 2
mid = 1

arr[mid] = 3
arr[mid + 1] = 5

3 < 5

We are moving uphill.
Peak is guaranteed on the right.

low = mid + 1 = 2

Now:
low = 2
high = 2

Loop stops because low == high.

Return index = 2.

arr[2] = 5, which is a peak.

Time Complexity: O(log n)
Space Complexity: O(1)
*/
