
/*
Question:
Hamiltonian Cycle (GFG)

Input:
V = Number of vertices.
graph = Adjacency matrix of an undirected graph.

Output:
true if a Hamiltonian Cycle exists.
false otherwise.

Approach:
1. Fix vertex 0 as the starting vertex.
2. Mark vertex 0 as visited.
3. Store vertex 0 in the current path.
4. Try every adjacent unvisited vertex.
5. Choose a valid next vertex.
6. Recursively explore the remaining graph.
7. If recursion fails, undo the selected vertex.
8. When all vertices are visited:
   Check whether the last vertex connects
   back to the starting vertex.
9. Return true if the cycle is complete.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution
{
private:
    bool solve(int node, vector<vector<int>> &graph, vector<int> &path, vector<bool> &visited, int V)
    {
        // Step 1: All vertices have been visited
        if (path.size() == V)
        {
            // Check whether cycle can close
            if (graph[node][path[0]] == 1)
            {
                return true;
            }

            return false;
        }

        // Step 2: Try every possible next vertex
        for (int next = 0; next < V; next++)
        {
            // Step 3: Check adjacency and visited state
            if (graph[node][next] == 1 && visited[next] == false)
            {
                // Step 4: Choose
                visited[next] = true;
                path.push_back(next);

                // Step 5: Explore
                if (solve(next, graph, path, visited, V))
                {
                    return true;
                }

                // Step 6: Undo
                path.pop_back();
                visited[next] = false;
            }
        }

        // No valid continuation found
        return false;
    }

public:
    bool check(int V, vector<vector<int>> &graph)
    {
        // Handle empty graph
        if (V == 0)
        {
            return false;
        }

        // Track visited vertices
        vector<bool> visited(V, false);

        // Store current path
        vector<int> path;

        // Fix vertex 0 as starting vertex
        visited[0] = true;
        path.push_back(0);

        return solve(0, graph, path, visited, V);
    }
};

int main()
{
    int V = 5;

    vector<vector<int>> graph =
        {
            {0, 1, 0, 1, 0},
            {1, 0, 1, 1, 1},
            {0, 1, 0, 0, 1},
            {1, 1, 0, 0, 1},
            {0, 1, 1, 1, 0}};

    Solution solution;

    bool answer = solution.check(V, graph);

    if (answer)
    {
        cout << "Hamiltonian Cycle exists." << endl;
    }
    else
    {
        cout << "Hamiltonian Cycle does not exist." << endl;
    }

    return 0;
}

/*
THEORY AND COMPLETE DRY RUN

1. PATTERN USED

   Recursion + Backtracking + Graph Traversal

   We construct a path that visits every
   vertex exactly once and returns to start.

   Choose:
       Select an adjacent unvisited vertex.

   Explore:
       Recursively continue from that vertex.

   Undo:
       Remove the vertex if no valid cycle
       can be completed through that choice.

2. STATE DESIGN

   node:
       Current vertex.

   path:
       Vertices selected in the current path.

   visited:
       Tracks vertices already included.

   graph:
       Adjacency matrix.

   V:
       Total number of vertices.

3. INITIAL STATE

   Starting vertex = 0.

   visited = [true, false, false, false, false]

   path = [0]

   Current vertex = 0.

   We fix vertex 0 to avoid exploring
   equivalent cycles from every starting vertex.

4. BASE CASE

   if (path.size() == V)

       Every vertex has been visited.

       Check:

           graph[node][path[0]] == 1

       If true:

           Cycle is complete.

           Return true.

       Otherwise:

           Return false.

5. INPUT

   V = 5

   Adjacency matrix:

       0 1 0 1 0
       1 0 1 1 1
       0 1 0 0 1
       1 1 0 0 1
       0 1 1 1 0

   Edges:

       0 -- 1
       0 -- 3
       1 -- 2
       1 -- 3
       1 -- 4
       2 -- 4
       3 -- 4

6. DOWNWARD JOURNEY

   CALL 1:

       solve(0)

       Current vertex = 0.

       Adjacent vertices:

           1 and 3.

       Try next = 1.

       Vertex 1 is adjacent and unvisited.

   CHOOSE:

       visited[1] = true

       path = [0, 1]

   EXPLORE:

       solve(1)

   CALL 2:

       solve(1)

       Current vertex = 1.

       Adjacent vertices:

           0, 2, 3, 4.

       Vertex 0 is already visited.

       Try vertex 2.

       Vertex 2 is adjacent and unvisited.

   CHOOSE:

       visited[2] = true

       path = [0, 1, 2]

   EXPLORE:

       solve(2)

   CALL 3:

       solve(2)

       Current vertex = 2.

       Adjacent vertices:

           1 and 4.

       Vertex 1 is already visited.

       Vertex 4 is unvisited.

   CHOOSE:

       visited[4] = true

       path = [0, 1, 2, 4]

   EXPLORE:

       solve(4)

   CALL 4:

       solve(4)

       Current vertex = 4.

       Adjacent vertices:

           1, 2 and 3.

       Vertices 1 and 2 are visited.

       Vertex 3 is unvisited.

   CHOOSE:

       visited[3] = true

       path = [0, 1, 2, 4, 3]

   EXPLORE:

       solve(3)

7. BASE CASE REACHED

   CALL 5:

       solve(3)

       path.size() == V

       5 == 5

       All vertices have been visited.

       Now check:

           graph[3][0] == 1

       Edge 3 -- 0 exists.

       Therefore:

           Return true.

8. RETURN JOURNEY

   solve(3) returns true.

   solve(4) receives true.

   solve(2) receives true.

   solve(1) receives true.

   solve(0) receives true.

   Successful choices are preserved.

9. FINAL HAMILTONIAN CYCLE

   path:

       0 -> 1 -> 2 -> 4 -> 3

   Closing edge:

       3 -> 0

   Complete cycle:

       0 -> 1 -> 2 -> 4 -> 3 -> 0

10. WHAT IF A PATH FAILS?

    Suppose we choose a vertex and
    eventually cannot visit all remaining
    vertices.

    The recursive call returns false.

    Undo:

        path.pop_back();

        visited[next] = false;

    This restores the previous path.

    The loop then tries another
    adjacent unvisited vertex.

    If all choices fail, false propagates
    to the previous recursive call.

11. COMPLETE RECURSION STRUCTURE

    solve(0)
       |
       |-- Choose 1
       |      |
       |      solve(1)
       |         |
       |         |-- Choose 2
       |         |      |
       |         |      solve(2)
       |         |         |
       |         |         |-- Choose 4
       |         |                |
       |         |                solve(4)
       |         |                   |
       |         |                   |-- Choose 3
       |         |                          |
       |         |                          solve(3)
       |         |                             |
       |         |                         Check 3 -> 0
       |         |                             |
       |         |                            true
       |         |
       |         |-- Other choices are not needed
       |             after success.
       |
       |-- Other starting choices are not needed
           after success.

12. TIME COMPLEXITY

    We fix the starting vertex.

    The remaining V-1 vertices can be
    considered in different orders.

    Maximum number of possible orders:

        (V - 1)!

    Checking adjacency using an adjacency
    matrix takes O(1).

    Each recursive call scans at most
    V possible next vertices.

    A loose upper bound is:

        O(V * (V - 1)!)

    Simplified:

        O(V!)

    The algorithm may terminate much earlier
    if a cycle is found or branches are pruned.

13. AUXILIARY SPACE COMPLEXITY

    Path array:

        O(V)

    Visited array:

        O(V)

    Recursion depth:

        O(V)

    Total auxiliary space:

        O(V)

    The adjacency matrix is input data.

14. OUTPUT SPACE COMPLEXITY

    The function returns only a boolean.

        O(1)

15. IMPORTANT OBSERVATIONS

    1. Every vertex must be visited exactly once.

    2. Starting vertex is fixed to 0.

    3. The starting vertex is marked visited
       before recursion begins.

    4. Only adjacent vertices can be selected.

    5. Already visited vertices are rejected.

    6. path.size() tracks the number of
       selected vertices.

    7. When path.size() == V, all vertices
       have been visited.

    8. Visiting all vertices is not enough.
       The cycle must close.

    9. The last vertex must have an edge
       back to the starting vertex.

    10. The starting vertex is repeated
        only to close the cycle.

    11. Backtracking restores both path
        and visited state.

    12. This is different from ordinary
        DFS traversal: we are constructing
        a constrained path, not merely
        visiting reachable vertices.

    13. A graph may be connected but still
        not have a Hamiltonian Cycle.

    14. A Hamiltonian Cycle is not the
        same as an Eulerian Cycle.

    15. Hamiltonian problems focus on
        visiting every vertex exactly once.

    16. Eulerian problems focus on
        traversing every edge exactly once.

END OF THEORY
*/
