
#include <iostream>
#include <vector>
using namespace std;

// Returns the index where target should be inserted.
int searchInsert(const vector<int> &nums, int target)
{
    int n = nums.size();

    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (nums[mid] >= target)
        {
            // Current position is a valid candidate.
            // Search for an earlier valid position.
            right = mid;
        }
        else
        {
            // Current element is smaller than target.
            left = mid + 1;
        }
    }

    return left;
}

int main()
{
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Invalid array size." << endl;
        return 0;
    }

    vector<int> nums(n);

    cout << "Enter sorted array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }

    int target;

    cout << "Enter target: ";
    cin >> target;

    int answer = searchInsert(nums, target);

    cout << "Search Insert Position: " << answer << endl;

    return 0;
}
