
#include <iostream>
#include <numeric>
using namespace std;

int pickedNumber = 6;

int guess(int num)
{
    if (num == pickedNumber)
    {
        return 0;
    }

    if (num > pickedNumber)
    {
        return -1;
    }

    return 1;
}

int guessNumber(int n)
{
    int low = 1;
    int high = n;

    while (low <= high)
    {
        int mid = midpoint(low, high);
        int result = guess(mid);

        if (result == 0)
        {
            return mid;
        }

        if (result == -1)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return -1;
}

int main()
{
    cout << guessNumber(10);
    return 0;
}
