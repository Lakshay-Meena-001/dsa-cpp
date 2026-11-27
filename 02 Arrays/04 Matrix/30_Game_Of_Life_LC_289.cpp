
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
30_Game_Of_Life_LC_289.cpp

Pattern:
Matrix Simulation

Approach:
1. Count all 8 neighbours of every cell.
2. Apply Game of Life rules using temporary states.
3. Convert temporary states into final states.

Core Idea:
Update the matrix in-place without losing the
original state required by neighbouring cells.

Temporary States:
1  = Originally Alive, remains Alive.
0  = Originally Dead, remains Dead.
-1 = Originally Alive, becomes Dead.
2  = Originally Dead, becomes Alive.

Time Complexity:
O(rows x cols)

Auxiliary Space:
O(1), excluding the fixed direction array.

Learning:
1. Direction Vectors
2. Neighbour Traversal
3. In-place State Transition
4. Matrix Simulation
*/

void gameOfLife(vector<vector<int>> &board)
{
    int rows = board.size();

    if (rows == 0 || board[0].empty())
    {
        return;
    }

    int cols = board[0].size();

    vector<pair<int, int>> directions = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            int aliveNeighbours = 0;

            for (auto direction : directions)
            {
                int newRow = row + direction.first;
                int newCol = col + direction.second;

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols)
                {
                    if (board[newRow][newCol] == 1 || board[newRow][newCol] == -1)
                    {
                        aliveNeighbours++;
                    }
                }
            }

            if (board[row][col] == 1)
            {
                if (aliveNeighbours < 2 || aliveNeighbours > 3)
                {
                    board[row][col] = -1;
                }
            }
            else if (aliveNeighbours == 3)
            {
                board[row][col] = 2;
            }
        }
    }

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            if (board[row][col] == -1)
            {
                board[row][col] = 0;
            }
            else if (board[row][col] == 2)
            {
                board[row][col] = 1;
            }
        }
    }
}

/*
Example:

Input:

4 3
0 1 0
0 0 1
1 1 1
0 0 0

Output:

0 0 0
1 0 1
0 1 1
0 1 0

Game of Life Rules:

1. Live cell with fewer than 2 live neighbours dies.
2. Live cell with 2 or 3 live neighbours survives.
3. Live cell with more than 3 live neighbours dies.
4. Dead cell with exactly 3 live neighbours becomes alive.


Dry Run:

Consider this initial board:

0 1 0
0 0 1
1 1 1
0 0 0

For every cell, count its 8 possible neighbours.
Ignore positions that are outside the matrix.

Temporary State Meaning:

-1:
The cell was originally alive but will die.
It must still count as alive for neighbour calculations.

2:
The cell was originally dead but will become alive.
It must still count as dead for neighbour calculations.

Example:

Suppose a live cell has only 1 live neighbour.

It violates the survival rule.

Change:
1 -> -1

But when another cell checks this neighbour,
-1 is counted as alive because it was originally alive.

Suppose a dead cell has exactly 3 live neighbours.

Change:
0 -> 2

But when another cell checks this neighbour,
2 is counted as dead because it was originally dead.

After processing all cells:

Pass 2 converts:

-1 -> 0
 2 -> 1

This produces the next generation.


Pattern Recognition:

Use this approach when:

1. Every cell's next state depends on its neighbours.
2. All cells must be updated simultaneously.
3. The original state is needed during updates.
4. Extra matrix allocation should be avoided.

Fast Recall:

Count 8 neighbours.

For a live cell:
Less than 2 or greater than 3 -> Dies.
2 or 3 -> Survives.

For a dead cell:
Exactly 3 -> Becomes alive.

Temporary Encoding:
1 -> -1 for Alive to Dead.
0 -> 2 for Dead to Alive.

Final Conversion:
-1 -> 0
2 -> 1


Complexity Analysis:

For every cell:
At most 8 neighbours are checked.

Total:
O(rows x cols x 8)

Time Complexity:
O(rows x cols)

Auxiliary Space:
O(1), because only a fixed number of
direction pairs and variables are used.


Edge Cases:

1. Single cell.
2. Single row.
3. Single column.
4. All cells dead.
5. All cells alive.
6. Cells at matrix boundaries.
7. Cells with exactly 2 or 3 live neighbours.


Common Mistakes:

1. Updating cells directly from 1 to 0.
2. Forgetting that -1 must count as originally alive.
3. Forgetting that 2 must count as originally dead.
4. Counting only 4 neighbours instead of 8.
5. Updating temporary states before all neighbours are checked.
6. Converting temporary states before completing Pass 1.


Revision Notes:

1. Visit every cell.
2. Count its valid 8 neighbours.
3. Apply the Game of Life rules.
4. Store transitions using -1 and 2.
5. Complete the first pass for the entire matrix.
6. Convert temporary values in the second pass.

Important:
The two-pass technique ensures that every cell
uses the previous generation's state,
even though the matrix is modified in-place.
*/

int main()
{
    int rows, cols;

    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0)
    {
        return 0;
    }

    vector<vector<int>> board(rows, vector<int>(cols));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cin >> board[i][j];
        }
    }

    gameOfLife(board);

    for (const auto &row : board)
    {
        for (int cell : row)
        {
            cout << cell << " ";
        }

        cout << '\n';
    }

    return 0;
}
