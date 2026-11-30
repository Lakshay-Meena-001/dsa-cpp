
/*
28_Find_in_Mountain_Array_LC_1095.cpp

Question:
Given a Mountain Array and a target,
return the minimum index where target exists.
If target is not present, return -1.

Input:
arr = [1, 2, 3, 4, 5, 3, 1]
target = 3

Output:
2
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Mock MountainArray interface for local practice
class MountainArray
{
private:
    vector<int> arr;

public:
    MountainArray(vector<int> values)
    {
        arr = values;
    }

    int get(int index)
    {
        return arr[index];
    }

    int length()
    {
        return arr.size();
    }
};

class Solution
{
private:
    unordered_map<int, int> cache;

    // Fetch value from cache or MountainArray API
    int getValue(int index, MountainArray &mountainArr)
    {
        // if value is already present in cache, return it
        if (cache.find(index) != cache.end())
        {
            return cache[index];
        }

        // value is not present in cache, fetch it from MountainArray API and store it in cache
        int value = mountainArr.get(index);
        cache[index] = value;

        return value;
    }

    // Find peak index using Binary Search
    int findPeak(MountainArray &mountainArr)
    {
        int low = 0;
        int high = mountainArr.length() - 1;

        while (low < high)
        {
            int mid = low + (high - low) / 2;

            if (getValue(mid, mountainArr) < getValue(mid + 1, mountainArr))
            {
                low = mid + 1;
            }
            else
            {
                high = mid;
            }
        }

        return low;
    }

    // Binary Search in ascending portion
    int searchAscending(MountainArray &mountainArr, int target, int low, int high)
    {
        while (low <= high)
        {
            int mid = low + (high - low) / 2;

            int value = getValue(mid, mountainArr);

            if (value == target)
            {
                return mid;
            }
            else if (value < target)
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

    // Binary Search in descending portion
    int searchDescending(MountainArray &mountainArr, int target, int low, int high)
    {
        while (low <= high)
        {
            int mid = low + (high - low) / 2;

            int value = getValue(mid, mountainArr);

            if (value == target)
            {
                return mid;
            }
            else if (value > target)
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

public:
    int findInMountainArray(int target, MountainArray &mountainArr)
    {
        cache.clear();

        int n = mountainArr.length();

        // Step 1: Find mountain peak
        int peak = findPeak(mountainArr);

        // Step 2: Search ascending portion first
        int leftResult = searchAscending(mountainArr, target, 0, peak);

        if (leftResult != -1)
        {
            return leftResult;
        }

        // Step 3: Search descending portion
        return searchDescending(
            mountainArr, target, peak + 1, n - 1);
    }
};

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 3, 1};
    int target = 3;

    MountainArray mountainArr(arr);

    Solution solution;

    cout << solution.findInMountainArray(
        target, mountainArr);

    return 0;
}

/*
Pattern Used:
Multiple Binary Search on Mountain Array.

1. Binary Search to find mountain peak.
2. Ascending Binary Search on left portion.
3. Descending Binary Search on right portion.
4. Hash Map Caching to reduce API calls.

Step-by-Step Algorithm:
1. Clear cache before starting a new search.
2. Get array length.
3. Find peak index using directional Binary Search.
4. Search [0, peak] using ascending Binary Search.
5. If target is found, return its index.
6. Otherwise search [peak + 1, n - 1]
   using descending Binary Search.
7. Return the result, or -1 if absent.

Dry Run:

arr = [1, 2, 3, 4, 5, 3, 1]
target = 3

Step 1: Find Peak

low = 0, high = 6
mid = 3

arr[3] = 4
arr[4] = 5

4 < 5
low = 4

Now:
low = 4, high = 6
mid = 5

arr[5] = 3
arr[6] = 1

3 > 1
high = 5

Now:
low = 4, high = 5
mid = 4

arr[4] = 5
arr[5] = 3

5 > 3
high = 4

Now:
low = 4, high = 4

Peak index = 4.

Step 2: Search Ascending Portion

Range = [0, 4]

low = 0, high = 4
mid = 2

arr[2] = 3

3 == target.

Return index = 2.

Descending search is not needed.

Time Complexity: O(log n)
Auxiliary Space Complexity: O(log n) for cache
*/
