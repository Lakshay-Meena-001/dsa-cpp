
/*
Question:
M Coloring Problem (GFG)

Input:
V = Number of vertices.
M = Maximum number of available colors.
graph = Adjacency matrix of an undirected graph.

Output:
true if the graph can be colored using
at most M colors without adjacent vertices
having the same color.
false otherwise.

Approach:
1. Initialize every vertex with color 0.
2. Start coloring from vertex 0.
3. Try colors from 1 to M for the current vertex.
4. Check whether the selected color is safe.
5. If safe:
   Choose the color.
   Recursively color the next vertex.
   If successful, return true.
   Otherwise, undo the color.
6. If all vertices are colored, return true.
7. If no valid assignment exists, return false.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    // Check whether a color is safe for current vertex
    bool isSafe(int node, vector<vector<int>> &graph, vector<int> &color, int col, int V)
    {
        // Check all adjacent vertices
        for (int k = 0; k < V; k++)
        {
            if (graph[node][k] == 1 &&
                color[k] == col)
            {
                return false;
            }
        }

        return true;
    }

    // Recursively color the graph
    bool solve(int node, vector<vector<int>> &graph, vector<int> &color, int M, int V)
    {
        // Step 1: All vertices have been colored
        if (node == V)
        {
            return true;
        }

        // Step 2: Try every available color
        for (int col = 1; col <= M; col++)
        {
            // Step 3: Check whether color is safe
            if (isSafe(node, graph, color, col, V))
            {
                // Step 4: Choose
                color[node] = col;

                // Step 5: Explore next vertex
                if (solve(node + 1, graph, color, M, V))
                {
                    return true;
                }

                // Step 6: Undo
                color[node] = 0;
            }
        }

        // No available color worked
        return false;
    }

public:
    bool graphColoring(vector<vector<int>> &graph, int M, int V)
    {
        // Initially, all vertices are uncolored
        vector<int> color(V, 0);

        // Start coloring from vertex 0
        return solve(0, graph, color, M, V);
    }
};

int main()
{
    int V = 4;
    int M = 3;

    vector<vector<int>> graph =
        {
            {0, 1, 1, 0},
            {1, 0, 1, 1},
            {1, 1, 0, 1},
            {0, 1, 1, 0}};

    Solution solution;

    bool answer = solution.graphColoring(
        graph,
        M,
        V);

    if (answer)
    {
        cout << "Graph can be colored." << endl;
    }
    else
    {
        cout << "Graph cannot be colored." << endl;
    }

    return 0;
}

/*
THEORY AND COMPLETE DRY RUN

1. PATTERN USED

   Recursion + Backtracking + Graph Coloring

   We assign colors to vertices one by one.

   Choose:
       Assign a color to the current vertex.

   Explore:
       Recursively color the next vertex.

   Undo:
       Remove the assigned color if the
       remaining graph cannot be colored.

2. STATE DESIGN

   node:
       Current vertex being colored.

   graph:
       Adjacency matrix.

   color:
       Color assigned to each vertex.

   M:
       Maximum number of available colors.

   V:
       Total number of vertices.

3. COLOR REPRESENTATION

   color[node] = 0

       Vertex is uncolored.

   color[node] = 1

       Vertex uses color 1.

   color[node] = 2

       Vertex uses color 2.

   color[node] = M

       Vertex uses color M.

4. BASE CASE

   if (node == V)

       All vertices have been colored.

       Return true.

5. SAFE COLOR CONDITION

   A color is unsafe if:

       graph[node][k] == 1

       AND

       color[k] == col

   Meaning:

       Vertex node and vertex k are adjacent
       and have the same color.

   Otherwise, the color is safe.

6. INPUT

   V = 4
   M = 3

   Adjacency matrix:

       0 1 1 0
       1 0 1 1
       1 1 0 1
       0 1 1 0

   Edges:

       0 -- 1
       0 -- 2
       1 -- 2
       1 -- 3
       2 -- 3

   Initial color array:

       [0, 0, 0, 0]

7. DOWNWARD JOURNEY

   CALL 1:

       solve(0)

       Current vertex = 0.

       Try color 1.

       Vertex 0 has no previously
       colored neighbors.

       Color 1 is safe.

   CHOOSE:

       color[0] = 1

       Color array:

           [1, 0, 0, 0]

   EXPLORE:

       solve(1)

   CALL 2:

       solve(1)

       Current vertex = 1.

       Adjacent vertices:

           0 and 2

       Vertex 0 has color 1.

       Try color 1:

           Conflict with vertex 0.

           Reject.

       Try color 2:

           No conflict.

           Safe.

   CHOOSE:

       color[1] = 2

       Color array:

           [1, 2, 0, 0]

   EXPLORE:

       solve(2)

   CALL 3:

       solve(2)

       Current vertex = 2.

       Adjacent vertices:

           0 and 1

       Vertex 0 has color 1.
       Vertex 1 has color 2.

       Try color 1:

           Conflict with vertex 0.

           Reject.

       Try color 2:

           Conflict with vertex 1.

           Reject.

       Try color 3:

           No conflict.

           Safe.

   CHOOSE:

       color[2] = 3

       Color array:

           [1, 2, 3, 0]

   EXPLORE:

       solve(3)

   CALL 4:

       solve(3)

       Current vertex = 3.

       Adjacent vertices:

           1 and 2

       Vertex 1 has color 2.
       Vertex 2 has color 3.

       Try color 1:

           No conflict.

           Safe.

   CHOOSE:

       color[3] = 1

       Color array:

           [1, 2, 3, 1]

   EXPLORE:

       solve(4)

8. BASE CASE REACHED

   CALL 5:

       solve(4)

       node == V

       4 == 4

       All vertices are colored.

       Return true.

9. RETURN JOURNEY

   solve(4) returns true.

   solve(3) receives true.

   solve(2) receives true.

   solve(1) receives true.

   solve(0) receives true.

   Successful assignments are preserved.

   Final color array:

       [1, 2, 3, 1]

10. FINAL RESULT

    Vertex 0 -> Color 1
    Vertex 1 -> Color 2
    Vertex 2 -> Color 3
    Vertex 3 -> Color 1

    No adjacent vertices share a color.

    Output:

        Graph can be colored.

11. BACKTRACKING EXAMPLE

    Suppose a vertex has no safe color.

    For example:

        All colors 1 to M conflict
        with already colored neighbors.

    The current call returns false.

    Its parent call receives false.

    The parent then executes:

        color[node] = 0;

    This removes the previous assignment.

    The parent tries its next available color.

    If all alternatives fail,
    false continues propagating upward.

12. COMPLETE RECURSION STRUCTURE

    solve(0)
       |
       |-- Try color 1
       |      |
       |      solve(1)
       |         |
       |         |-- Try color 1: Conflict
       |         |
       |         |-- Try color 2
       |                |
       |                solve(2)
       |                   |
       |                   |-- Try color 1: Conflict
       |                   |-- Try color 2: Conflict
       |                   |-- Try color 3
       |                          |
       |                          solve(3)
       |                             |
       |                             |-- Try color 1
       |                                    |
       |                                    solve(4)
       |                                       |
       |                                      true

13. TIME COMPLEXITY

    Each vertex can have at most M
    color choices.

    There are V vertices.

    Maximum search-tree leaves:

        M^V

    For every attempted assignment,
    isSafe scans at most V vertices.

    Therefore:

        O(V * M^V)

    This is a loose upper bound.

    Actual search can be much smaller
    because conflicting assignments
    are rejected early.

14. AUXILIARY SPACE COMPLEXITY

    Color array:

        O(V)

    Recursion depth:

        O(V)

    Total auxiliary space:

        O(V)

    The adjacency matrix is input data
    and is not counted as auxiliary space.

15. OUTPUT SPACE COMPLEXITY

    The function returns only one boolean.

        O(1)

16. IMPORTANT OBSERVATIONS

    1. Every vertex must receive one color.

    2. Color 0 represents an uncolored vertex.

    3. Adjacent vertices cannot share a color.

    4. Non-adjacent vertices may share a color.

    5. isSafe checks only adjacent vertices.

    6. The algorithm processes vertices
       in a fixed order.

    7. Each vertex tries colors from 1 to M.

    8. A safe color is selected before recursion.

    9. A failed recursive call triggers undo.

    10. The base case is node == V.

    11. The function returns true as soon as
        one complete coloring is found.

    12. It does not generate every coloring.

    13. This is a constraint satisfaction problem.

    14. Backtracking explores alternative
        assignments when a conflict occurs.

    15. A greedy assignment alone is not
        sufficient to guarantee a solution.

    16. The order of vertices and colors
        can influence how quickly a solution
        is discovered.

END OF THEORY
*/
