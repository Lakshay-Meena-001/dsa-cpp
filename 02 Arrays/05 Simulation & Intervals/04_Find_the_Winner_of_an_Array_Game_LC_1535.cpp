
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Problem:
34_Find_The_Winner_Of_An_Array_Game_LC_1535.cpp

Pattern:
Array Simulation + Greedy

Approach:
1. Assume the first element is the current winner.
2. Compare the winner with the next element.
3. If the next element is greater, it becomes the new winner.
4. Otherwise, the current winner gets another win.
5. Return the winner when consecutive wins reach k.
6. If no winner reaches k, return the maximum element.

Core Idea:
The winner stays in the game while the loser
moves to the end of the array.

We only need to track the current winner
and its consecutive wins.

Time Complexity:
O(n)

Auxiliary Space:
O(1)

Learning:
1. Array Simulation
2. Consecutive Win Tracking
3. Greedy Observation
4. Maximum Element Optimization
*/


int getWinner(const vector<int>& arr, int k)
{
    if (arr.empty())
    {
        return -1;
    }

    int winner = arr[0];
    int wins = 0;

    for (int i = 1; i < arr.size(); i++)
    {
        if (arr[i] > winner)
        {
            winner = arr[i];
            wins = 1;
        }
        else
        {
            wins++;
        }

        if (wins == k)
        {
            return winner;
        }
    }

    return *max_element(arr.begin(), arr.end());
}


/*
Example:

Input:

arr = [2, 1, 3, 5, 4, 6, 7]
k = 2

Output:
5

Explanation:

The winner must achieve 2 consecutive wins.


Dry Run:

Initial:

winner = 2
wins = 0

Round 1:

winner = 2
challenger = 1

2 > 1

Winner remains 2.
wins = 1

Round 2:

winner = 2
challenger = 3

3 > 2

New winner = 3.
wins = 1

Round 3:

winner = 3
challenger = 5

5 > 3

New winner = 5.
wins = 1

Round 4:

winner = 5
challenger = 4

5 > 4

Winner remains 5.
wins = 2

Since wins == k:

Return 5.


Pattern Recognition:

Use this approach when:
1. One element remains the winner after winning.
2. Only consecutive wins matter.
3. Loser movement does not affect the comparison logic.
4. We need to avoid unnecessary array rearrangement.

Fast Recall:

If challenger > winner:
    winner = challenger
    wins = 1

Otherwise:
    wins++

If wins == k:
    return winner

If loop finishes:
    return maximum element.


Complexity Analysis:

The loop visits at most n - 1 elements.

Time Complexity:
O(n)

max_element:
O(n) in the worst case.

Overall Time:
O(n)

Auxiliary Space:
O(1)

No additional array or queue is required.


Edge Cases:

1. k = 1.
2. First element is already the maximum.
3. Maximum element appears at the end.
4. k is greater than the number of possible rounds.
5. Array contains only two elements.
6. Winner changes multiple times.


Common Mistakes:

1. Resetting wins to 0 instead of 1
   when a new winner appears.
2. Counting total wins instead of consecutive wins.
3. Rearranging the entire array unnecessarily.
4. Forgetting to return the maximum element
   when k is not reached during traversal.


Revision Notes:

1. Track the current winner.
2. Track consecutive wins.
3. A stronger challenger becomes the new winner.
4. A weaker challenger increases the win count.
5. Stop when consecutive wins reach k.
6. The maximum element is guaranteed to win eventually.

Important:
Once the maximum element becomes the winner,
no other element can defeat it.
*/


int main()
{
    vector<int> arr = {2, 1, 3, 5, 4, 6, 7};

    int k = 2;

    cout << getWinner(arr, k) << '\n';

    return 0;
}
