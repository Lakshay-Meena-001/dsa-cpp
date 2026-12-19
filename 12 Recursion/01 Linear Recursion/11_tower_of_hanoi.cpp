/*
Question:
Solve the Tower of Hanoi problem using recursion.

Given N disks and three rods:
Source (A), helper (B), Destination (C).

Move all N disks from Source to Destination.

Rules:
1. Only one disk can be moved at a time.
2. Only the top disk can be moved.
3. A larger disk cannot be placed on a smaller disk.

Input:
N = 3

Output:
Move disk 1 from A to C
Move disk 2 from A to B
Move disk 1 from C to B
Move disk 3 from A to C
Move disk 1 from B to A
Move disk 2 from B to C
Move disk 1 from A to C

Total Moves = 7

Approach:
1. If n == 0, return.
2. Move n-1 disks from Source to helper
   using Destination as helper.
3. Move the largest disk from Source to Destination.
4. Move n-1 disks from helper to Destination
   using Source as helper.
*/

#include <iostream>
using namespace std;

// Solves Tower of Hanoi using recursion.
void towerOfHanoi(int n, char source, char helper, char destination)
{
    // Base Case:
    if (n == 0)
    {
        return;
    }

    // First Recursive Call:
    // Move n-1 disks from Source to helper
    // using Destination as helper.
    towerOfHanoi(n - 1, source, destination, helper);

    // Current Operation:
    // Move the largest remaining disk
    // from Source to Destinat
    cout << "Move disk " << n << " from " << source << " to " << destination << endl;

    // Second Recursive Call:
    // Move n-1 disks from helper to Destination
    // using Source as helper.
    towerOfHanoi(n - 1, helper, source, destination);
}

int main()
{
    int n = 3;

    if (n < 0)
    {
        cout << "Enter a non-negative number." << endl;
    }
    else
    {
        cout << "Tower of Hanoi for " << n << " disks:" << endl;

        towerOfHanoi(n, 'A', 'B', 'C');
    }

    return 0;
}

/*
Pattern Used:
Tree Recursion
Two Recursive Calls
Linear Input Reduction
Recursive Problem Decomposition

Dry Run:

towerOfHanoi(3, A, B, C)

Step 1:
Move 2 disks from A to B using C.

Step 2:
Move disk 3 from A to C.

Step 3:
Move 2 disks from B to C using A.

Recursive Structure:

H(3, A, B, C)

    First Recursive Call:
    H(2, A, C, B)

        First Recursive Call:
        H(1, A, B, C)

            H(0, A, C, B)
            Move disk 1 from A to C
            H(0, B, A, C)

        Move disk 2 from A to B

        Second Recursive Call:
        H(1, C, A, B)

            H(0, C, B, A)
            Move disk 1 from C to B
            H(0, A, C, B)

    Move disk 3 from A to C

    Second Recursive Call:
    H(2, B, A, C)

        First Recursive Call:
        H(1, B, C, A)

            H(0, B, A, C)
            Move disk 1 from B to A
            H(0, C, B, A)

        Move disk 2 from B to C

        Second Recursive Call:
        H(1, A, B, C)

            H(0, A, C, B)
            Move disk 1 from A to C
            H(0, B, A, C)

Return Journey:

Each recursive call completes its first subproblem,
performs one disk move, and then completes its
second subproblem.

Total Moves:

M(n) = 2 * M(n - 1) + 1

Base Case:
M(0) = 0

Expansion:

M(n) = 2M(n - 1) + 1
     = 2[2M(n - 2) + 1] + 1
     = 4M(n - 2) + 3
     = 2^n - 1

For N = 3:

M(3) = 2^3 - 1
     = 7

Time Complexity:
O(2^N)

Exact number of moves:
2^N - 1
 helper Space Complexity:
O(N)

Maximum recursive call-stack depth is O(N).

Important:
1. Tower of Hanoi makes two recursive calls.
2. Each recursive call reduces the number of disks by one.
3. Each non-base call performs exactly one disk move.
4. Total minimum moves are 2^N - 1.
5. Time complexity is exponential.
6. helper stack space is linear.
7. The first recursive call moves smaller disks to helper.
8. The second recursive call moves them to Destination.
*/