
#include <iostream>
#include <vector>
#include <set>
#include <cstring>
#include <algorithm>
using namespace std;

class Solution
{
private:
    // Memoization
    int earliestMemo[29][29][29];
    int latestMemo[29][29][29];
    bool visited[29][29][29];

    // Add the contribution of a winner to our position counts
    pair<int, int> updateCount(
        int winner,
        int firstPlayer,
        int secondPlayer)
    {
        int before = 0;
        int between = 0;

        if (winner < firstPlayer)
        {
            before = 1;
        }
        else if (winner > firstPlayer &&
                 winner < secondPlayer)
        {
            between = 1;
        }

        return {before, between};
    }

    // Returns {earliest round, latest round}
    pair<int, int> solve(
        int n,
        int firstPlayer,
        int secondPlayer)
    {
        // Base case:
        // The two special players meet in this round
        if (firstPlayer + secondPlayer == n + 1)
        {
            return {1, 1};
        }

        // Return previously calculated result
        if (visited[n][firstPlayer][secondPlayer])
        {
            return {
                earliestMemo[n][firstPlayer][secondPlayer],
                latestMemo[n][firstPlayer][secondPlayer]};
        }

        visited[n][firstPlayer][secondPlayer] = true;

        // Each pair stores:
        // {number of winners before firstPlayer,
        //  number of winners between the two players}
        set<pair<int, int>> states;

        states.insert({0, 0});

        // Process all first-round matches
        for (int i = 1; i <= n / 2; i++)
        {
            int j = n + 1 - i;

            vector<int> possibleWinners;

            // Special player must win
            if (i == firstPlayer || j == firstPlayer)
            {
                possibleWinners.push_back(firstPlayer);
            }
            else if (i == secondPlayer || j == secondPlayer)
            {
                possibleWinners.push_back(secondPlayer);
            }
            else
            {
                // Either player can win
                possibleWinners.push_back(i);
                possibleWinners.push_back(j);
            }

            set<pair<int, int>> nextStates;

            // Extend all currently possible count states
            for (auto state : states)
            {
                int before = state.first;
                int between = state.second;

                for (int winner : possibleWinners)
                {
                    auto contribution = updateCount(
                        winner,
                        firstPlayer,
                        secondPlayer);

                    nextStates.insert({before + contribution.first,
                                       between + contribution.second});
                }
            }

            states = nextStates;
        }

        // If n is odd, the middle player gets a bye
        if (n % 2 == 1)
        {
            int middlePlayer = (n + 1) / 2;

            auto contribution = updateCount(
                middlePlayer,
                firstPlayer,
                secondPlayer);

            set<pair<int, int>> nextStates;

            for (auto state : states)
            {
                nextStates.insert({state.first + contribution.first,
                                   state.second + contribution.second});
            }

            states = nextStates;
        }

        int nextN = (n + 1) / 2;

        int earliest = n;
        int latest = 0;

        // Explore every distinct possible next-round state
        for (auto state : states)
        {
            int before = state.first;
            int between = state.second;

            int newFirst = before + 1;

            int newSecond = before + between + 2;

            pair<int, int> result = solve(
                nextN,
                newFirst,
                newSecond);

            // Add one because we are moving
            // from the current round to the next round
            earliest = min(earliest, result.first + 1);
            latest = max(latest, result.second + 1);
        }

        earliestMemo[n][firstPlayer][secondPlayer] = earliest;
        latestMemo[n][firstPlayer][secondPlayer] = latest;

        return {earliest, latest};
    }

public:
    vector<int> earliestAndLatest(
        int n,
        int firstPlayer,
        int secondPlayer)
    {
        memset(visited, false, sizeof(visited));

        pair<int, int> result = solve(
            n,
            firstPlayer,
            secondPlayer);

        return {result.first, result.second};
    }
};

int main()
{
    Solution obj;

    int n = 11;
    int firstPlayer = 2;
    int secondPlayer = 4;

    vector<int> result = obj.earliestAndLatest(
        n,
        firstPlayer,
        secondPlayer);

    cout << "Earliest round: " << result[0] << endl;
    cout << "Latest round: " << result[1] << endl;

    return 0;
}

/*
THEORY

Problem:
LeetCode 1900 - The Earliest and Latest Rounds
Where Players Compete

Pattern:
Recursion + Memoization
+ State-Space Enumeration
+ Tournament Simulation

Input:
n = Number of players
firstPlayer = First special player's position
secondPlayer = Second special player's position

Special Players:
Both special players always win their matches.
Tournament ends when they meet.

Meeting Condition:
firstPlayer + secondPlayer == n + 1

Recursive State:
solve(n, firstPlayer, secondPlayer)

Meaning:
Return earliest and latest possible meeting rounds
starting from the current round.

State-Space Representation:
DP[n][firstPlayer][secondPlayer]

Position Counting:
before = Advancing players before firstPlayer.
between = Advancing players strictly between
          firstPlayer and secondPlayer.

Next Positions:
newFirst = before + 1

newSecond = before + between + 2

Next Round Size:
nextN = (n + 1) / 2

Match Processing:
1. Pair i with n + 1 - i.
2. If a special player is in the match,
   that special player must win.
3. Otherwise, either player can win.
4. If n is odd, process the middle player's bye.
5. Deduplicate identical count states using set.

Recursive Transition:
solve(nextN, newFirst, newSecond)

Answer Combination:
earliest = min(childEarliest + 1)
latest   = max(childLatest + 1)

Base Case:
If firstPlayer + secondPlayer == n + 1:
Return {1, 1}.

Dry Run:
n = 11
firstPlayer = 2
secondPlayer = 4

Meeting check:
2 + 4 = 6
11 + 1 = 12

They do not meet in the current round.

Possible first-round winners:
Match 1 vs 11:
Winner 1 or 11.

Match 2 vs 10:
Player 2 must win.

Match 3 vs 9:
Winner 3 or 9.

Match 4 vs 8:
Player 4 must win.

Match 5 vs 7:
Winner 5 or 7.

Player 6 gets a bye.

Count before = 0 or 1.
Count between = 0 or 1.

Next positions:
newFirst = before + 1
newSecond = before + between + 2

Possible next states:
(1, 2), (1, 3), (2, 3)

Each distinct state is solved recursively.

Time Complexity:
Depends on the number of reachable memoized states
and distinct count states generated per state.

For one state:
At most O(n) matches are processed.
The set of possible (before, between) pairs
has at most O(n^2) combinations.

A conservative upper bound per state is O(n^3 log n)
with ordered-set operations.

Memoized state count is bounded by O(n^3).

Auxiliary Space:
O(n^3) for memoization tables.
Additional temporary state storage is O(n^2).

Important Observations:
1. Pairing is symmetric.
2. Special players always advance unless they meet.
3. Their next positions depend on winners before
   and between them.
4. Different match outcomes can produce identical
   next positions.
5. Deduplicate equivalent states.
6. Memoize using n, firstPlayer and secondPlayer.
7. Earliest uses minimum; latest uses maximum.

Interview Follow-ups:
1. Why is the meeting condition f + s = n + 1?
2. Why do we track before and between?
3. Why does an odd tournament have a bye?
4. Why can identical count states be merged?
5. Why do we add one to the child's round?
6. Why do we need both minimum and maximum?
*/
