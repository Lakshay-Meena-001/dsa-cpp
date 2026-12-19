
/*
Question:
Sorted array mein Exponential Search se discovered range ke
andar Binary Search karke target ka index find karo.
Target absent ho toh -1 return karo.

Input:
arr = [1, 2, 4, 8, 16, 32, 64, 128]
target = 32

Output:
5

Approach:
1. Exponential Expansion se possible range find karo.
2. Us range ke andar Binary Search apply karo.
*/

#include <iostream>
#include <vector>
using namespace std;

pair<int, int> findRange(vector<int> &arr, int target)
{
    int n = arr.size();

    if (n == 0)
    {
        return {-1, -1};
    }

    if (arr[0] >= target)
    {
        return {0, 0};
    }

    int low = 0;
    int high = 1;

    while (high < n && arr[high] < target)
    {
        low = high;

        if (high > n / 2)
        {
            high = n;
        }
        else
        {
            high *= 2;
        }
    }

    if (high >= n)
    {
        high = n - 1;
    }

    return {low, high};
}

int binarySearch(vector<int> &arr, int low, int high, int target)
{
    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            return mid;
        }

        if (arr[mid] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

int searchInUnboundedArray(vector<int> &arr, int target)
{
    pair<int, int> range = findRange(arr, target);

    if (range.first == -1)
        return -1;

    return binarySearch(arr, range.first, range.second, target);
}

int main()
{
    vector<int> arr = {1, 2, 4, 8, 16, 32, 64, 128};
    int target = 32;

    cout << searchInUnboundedArray(arr, target);

    return 0;
}

/*
Pattern Used:
Exponential Search + Binary Search.

Step-by-Step Algorithm:
1. Find a possible range using Exponential Expansion.
2. Initialize Binary Search with that range.
3. Calculate mid.
4. If arr[mid] == target, return mid.
5. If arr[mid] < target, search right.
6. Otherwise, search left.
7. If target is absent, return -1.

Dry Run:
arr = [1, 2, 4, 8, 16, 32, 64, 128]
target = 32

Range Finding:
high = 1 -> arr[1] = 2
high = 2 -> arr[2] = 4
high = 4 -> arr[4] = 16
high = 8 -> Out of bounds

Discovered Range = [4, 7]

Binary Search:
low = 4, high = 7
mid = 5
arr[5] = 32

Target found. Return 5.

Time Complexity:
Range Finding: O(log p)
Binary Search: O(log p)
Overall: O(log p)

Space Complexity: O(1)

Important:
- Empty array returns -1.
- Target absent hone par -1 return hota hai.
- Binary Search sirf discovered range mein chalegi.
- Array sorted hona necessary hai.

Learning:
Exponential Search finds the possible range.
Binary Search finds the exact target inside that range.
*/
