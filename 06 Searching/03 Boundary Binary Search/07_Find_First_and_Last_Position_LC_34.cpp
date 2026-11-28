#include <iostream>
#include <vector>
using namespace std;

int firstOccurrence(vector<int>& arr, int target)
{
    int n = arr.size();

    int low = 0;
    int high = n - 1;

    int answer = -1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            answer = mid;
            high = mid - 1;
        }
        else if (arr[mid] > target)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return answer;
}

int main()
{
    vector<int> arr = {1, 2, 2, 2, 5, 7, 9};

    cout << firstOccurrence(arr, 2) << endl;  // 1
    cout << firstOccurrence(arr, 5) << endl;  // 4
    cout << firstOccurrence(arr, 8) << endl;  // -1
    cout << firstOccurrence(arr, 1) << endl;  // 0
    cout << firstOccurrence(arr, 9) << endl;  // 6

    vector<int> emptyArray;
    cout << firstOccurrence(emptyArray, 5) << endl; // -1

    return 0;
}
