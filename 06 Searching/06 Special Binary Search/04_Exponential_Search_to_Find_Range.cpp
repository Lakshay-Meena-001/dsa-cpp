
/*
Question:
Sorted array mein target ke liye possible search range find karo.
Array ka size unknown assume kiya gaya hai.

Input:
arr = [1, 2, 4, 8, 16, 32, 64, 128]
target = 32

Output:
Range = [4, 7]

Approach:
Exponential Expansion - index ko double karte jao
jab tak current element target se chhota ho.
*/

#include <iostream>
#include <vector>
using namespace std;

pair<int, int> findRange(vector<int> &arr, int target)
{
    int n = arr.size();

    //check karo ki array empty hai ya nahi
    if (n == 0)
    {
        return {-1, -1};
    }

    // check karo ki first element target se bada ya equal hai ya nahi
    if (arr[0] >= target)
    {
        return {0, 0};
    }

    // to low ko 0 aur high ko 1 se initialize karo
    int low = 0;
    int high = 1;

    // check karo ki high index array ke size se chhota hai aur arr[high] target se chhota hai
    while (high < n && arr[high] < target)
    {
        // low ko high se update karo kyuki target abhi tak nahi mila hai and hume range find karni hai
        low = high;

        // check karo ki high index array ke size ka aadha se bada hai ya nahi kyuki agar aar bada hai toh high ko array ke size se set kar do
        if (high > n / 2)
        {
            high = n;
        }
        else
        {
            high *= 2;
        }
    }

    //agar high index array ke size se bada hai toh high ko array ke size - 1 se set kar do
    if (high >= n)
    {
        high = n - 1;
    }

    return {low, high};
}

int main()
{
    vector<int> arr = {1, 2, 4, 8, 16, 32, 64, 128};
    int target = 32;

    pair<int, int> range = findRange(arr, target);

    if (range.first == -1)
        cout << "No valid range";
    else
        cout << "Range: [" << range.first << ", "
             << range.second << "]";

    return 0;
}

/*
Pattern Used:
Exponential Search / Exponential Expansion.

Step-by-Step Algorithm:
1. Check whether array is empty.
2. Check the first element.
3. Initialize low = 0 and high = 1.
4. While arr[high] < target:
   - Set low = high.
   - Double high.
5. If high exceeds array size, set high = n - 1.
6. Return the discovered range [low, high].

Dry Run:
arr = [1, 2, 4, 8, 16, 32, 64, 128]
target = 32

high = 1: arr[1] = 2 < 32
low = 1, high = 2

high = 2: arr[2] = 4 < 32
low = 2, high = 4

high = 4: arr[4] = 16 < 32
low = 4, high = 8

high = 8: Out of bounds
Correct high = 7

Final Range = [4, 7]

Time Complexity:
O(log p), where p is the target position.

Space Complexity:
O(1)

Important:
- Empty array returns {-1, -1}.
- First element >= target gives range [0, 0].
- Boundary check prevents out-of-bounds access.
- This program only finds the range, not the target index.

Learning:
Exponential Expansion doubles the search boundary.
It finds a possible range much faster than linear expansion.
*/
