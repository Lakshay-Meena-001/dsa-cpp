
#include <iostream>
#include <vector>
using namespace std;

// Returns the first index where letters[index] > target.
int upperBound(const vector<char> &letters, char target)
{
    int n = letters.size();

    int left = 0;
    int right = n;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (letters[mid] > target)
        {
            // Current character is a valid candidate.
            // Search for an earlier valid character.
            right = mid;
        }
        else
        {
            // Current character is <= target.
            left = mid + 1;
        }
    }

    return left;
}

// Returns the smallest character strictly greater than target.
// If none exists, returns the first character.
char nextGreatestLetter(const vector<char> &letters, char target)
{
    int index = upperBound(letters, target);

    // Wrap around to index 0 when index == n.
    return letters[index % letters.size()];
}

int main()
{
    int n;

    cout << "Enter number of letters: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid input: letters must not be empty."
             << endl;
        return 0;
    }

    vector<char> letters(n);

    cout << "Enter sorted letters: ";

    for (int i = 0; i < n; i++)
    {
        cin >> letters[i];
    }

    char target;

    cout << "Enter target: ";
    cin >> target;

    char answer = nextGreatestLetter(letters, target);

    cout << "Smallest letter greater than target: "
         << answer << endl;

    return 0;
}
