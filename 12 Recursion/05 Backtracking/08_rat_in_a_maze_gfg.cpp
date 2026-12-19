
/*
Question:
Rat in a Maze (GFG)

Input:
An n x n binary matrix.
1 represents an open cell.
0 represents a blocked cell.

Output:
All valid paths from (0, 0) to (n-1, n-1).

Approach:
1. Start recursion from cell (0, 0).
2. Check boundary, blocked cell and visited conditions.
3. If destination is reached, store the current path.
4. Mark the current cell as visited.
5. Explore directions in D, L, R, U order.
6. For every direction:
   Choose the direction character.
   Explore the next cell recursively.
   Undo the direction character.
7. Unmark the current cell after exploring all directions.
8. Return all valid paths.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution
{
private:
    void solve(vector<vector<int>> &maze, int n, int row, int col, vector<vector<bool>> &visited, string &currentPath, vector<string> &result)
    {
        // Step 1: Check invalid conditions
        if (row < 0 || col < 0 || row >= n || col >= n || maze[row][col] == 0 || visited[row][col] == true)
        {
            return;
        }

        // Step 2: Destination reached
        if (row == n - 1 && col == n - 1)
        {
            result.push_back(currentPath);
            return;
        }

        // Step 3: Mark current cell as visited
        visited[row][col] = true;

        // Step 4: Explore Down

        currentPath.push_back('D');

        solve(maze, n, row + 1, col, visited, currentPath, result);

        currentPath.pop_back();

        // Step 5: Explore Left

        currentPath.push_back('L');

        solve(maze, n, row, col - 1, visited, currentPath, result);

        currentPath.pop_back();

        // Step 6: Explore Right

        currentPath.push_back('R');

        solve(maze, n, row, col + 1, visited, currentPath, result);

        currentPath.pop_back();

        // Step 7: Explore Up

        currentPath.push_back('U');

        solve(maze, n, row - 1, col, visited, currentPath, result);

        currentPath.pop_back();

        // Step 8: Undo visited state
        visited[row][col] = false;
    }

public:
    vector<string> findPath(vector<vector<int>> &maze, int n)
    {
        vector<string> result;

        // Empty or blocked starting cell
        if (n == 0 || maze[0][0] == 0)
        {
            return result;
        }

        // Visited matrix
        vector<vector<bool>> visited(n, vector<bool>(n, false));

        // Current path
        string currentPath = "";

        // Start recursion from (0, 0)
        solve(maze, n, 0, 0, visited, currentPath, result);

        return result;
    }
};

int main()
{
    int n = 2;

    vector<vector<int>> maze = {{1, 1}, {1, 1}};

    Solution solution;

    vector<string> result = solution.findPath(maze, n);

    cout << "Valid Paths:" << endl;

    if (result.empty())
    {
        cout << "No path exists." << endl;
    }

    for (string path : result)
    {
        cout << path << endl;
    }

    return 0;
}

/*
THEORY AND COMPLETE DRY RUN

1. PATTERN USED

   Recursion + Backtracking + Grid Traversal

   We explore all possible paths from source
   to destination.

   Choose:
       Add a direction to currentPath.

   Explore:
       Recursively visit the next cell.

   Undo:
       Remove the direction and restore
       the visited state.

2. STATE DESIGN

   row:
       Current row of the rat.

   col:
       Current column of the rat.

   visited:
       Tracks cells already used in the
       current path.

   currentPath:
       Stores directions taken so far.

   result:
       Stores all successful paths.

3. DRY RUN

   Input:

       1 1
       1 1

   Start = (0, 0)
   Destination = (1, 1)

   Initial state:

       currentPath = ""
       visited = all false

   We explore directions in this order:

       D -> L -> R -> U

4. DOWNWARD JOURNEY

   Call 1:

       solve(0, 0, "")

       Current cell = (0, 0)
       Valid cell.

       Mark visited[0][0] = true.

       Explore D.

   Call 2:

       solve(1, 0, "D")

       Current cell = (1, 0)
       Valid cell.

       Mark visited[1][0] = true.

       Explore D.

   Call 3:

       solve(2, 0, "DD")

       Row 2 is outside the maze.

       Return.

       Undo last direction D.

       currentPath = "D"

       Explore L.

   Call 4:

       solve(1, -1, "DL")

       Column -1 is invalid.

       Return.

       Undo L.

       currentPath = "D"

       Explore R.

   Call 5:

       solve(1, 1, "DR")

       Destination reached!

       Store "DR" in result.

       Return.

       Undo R.

       currentPath = "D"

       Explore U.

   Call 6:

       solve(0, 0, "DU")

       Cell (0, 0) is already visited.

       Return.

       Undo U.

       Unmark visited[1][0].

       Return to (0, 0).

       Undo the initial D.

       currentPath = ""

5. CONTINUE FROM START

   At (0, 0), D exploration is complete.

   Now explore L.

       solve(0, -1, "L")

       Invalid column.

       Return.

       Undo L.

   Now explore R.

       solve(0, 1, "R")

       Valid cell.

       Mark visited[0][1] = true.

       Explore D.

   Call:

       solve(1, 1, "RD")

       Destination reached!

       Store "RD" in result.

       Return.

       Undo D.

   Explore remaining directions.

       L -> (0, 0), already visited.
       R -> (0, 2), outside the maze.
       U -> (-1, 1), outside the maze.

   Unmark visited[0][1].

   Return to start.

6. RETURN JOURNEY

   Every recursive call returns to its
   previous call.

   At each return:

       1. Remove the last direction.
       2. Restore the visited state.
       3. Continue exploring remaining choices.

   This restoration allows alternative
   paths to reuse cells.

7. FINAL OUTPUT

   DR
   RD

   Both paths are valid.

8. TIME COMPLEXITY

   Let:

       V = n * n

       V is the total number of cells.

   Each cell can be visited at most once
   in a particular path.

   However, the number of possible simple
   paths in a grid can be exponential.

   A broad upper bound for the search tree:

       O(4^(n*n))

   Copying each successful path into the
   result requires O(n*n) in the worst case.

   Therefore, an output-sensitive upper
   bound can be written as:

       O(4^(n*n) + P*n*n)

   where P is the number of valid paths.

   This is a loose upper bound, not a tight
   characterization of every maze.

9. AUXILIARY SPACE COMPLEXITY

   Visited matrix:

       O(n*n)

   Recursion depth:

       O(n*n)

   Current path:

       O(n*n)

   Total auxiliary space:

       O(n*n)

10. OUTPUT SPACE COMPLEXITY

   If P valid paths exist and each path
   contains at most O(n*n) moves:

       O(P*n*n)

   This is the memory needed to store
   the returned paths.

11. IMPORTANT OBSERVATIONS

   1. A grid problem can be converted into
      a recursive state using row and col.

   2. Boundary checking is essential.

   3. A blocked cell cannot be explored.

   4. The visited matrix prevents cycles.

   5. Marking visited prevents revisiting
      a cell in the same path.

   6. Unmarking visited allows other paths
      to use that cell.

   7. The path string represents the
      decisions made along the journey.

   8. push_back() is the Choose operation.

   9. Recursive call is the Explore operation.

   10. pop_back() is the Undo operation.

   11. Direction order determines the
       order in which solutions are found.

   12. Here D, L, R, U gives lexicographical
       ordering of the direction strings.

   13. This is not ordinary DFS alone.
       It is DFS with path-specific state
       restoration.

   14. The destination is a successful
       termination condition.

   15. A path is not the same as a cell.
       The same cell may appear in multiple
       different valid paths.

   16. For a 1 x 1 open maze, the destination
       is also the starting cell. The valid
       path is an empty string.

   17. If the starting cell is blocked,
       no path can exist.

========================================================
END OF THEORY
========================================================
*/
