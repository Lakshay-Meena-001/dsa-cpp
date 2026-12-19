
#include <iostream>
using namespace std;

// Move n disks from source to destination
// using auxiliary as the helper rod.
void towerOfHanoi(int n, char source, char auxiliary, char destination)
{
    // Base case: No disks left to move.
    if (n == 0)
    {
        return;
    }

    // Step 1: Move top n-1 disks from source to auxiliary.
    // Destination acts as the helper rod here.
    towerOfHanoi(n - 1, source, destination, auxiliary);

    // Step 2: Move the largest remaining disk to destination.
    cout << "Move disk " << n
         << " from " << source
         << " to " << destination << '\n';

    // Step 3: Move n-1 disks from auxiliary to destination.
    // Source acts as the helper rod here.
    towerOfHanoi(n - 1, auxiliary, source, destination);
}

int main()
{
    int n;

    cout << "Enter number of disks: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Number of disks cannot be negative.\n";
        return 0;
    }

    cout << "\nSteps to solve Tower of Hanoi:\n";

    towerOfHanoi(n, 'A', 'B', 'C');

    return 0;
}

/*
THEORY: TOWER OF HANOI

1. Problem:
   Move n disks from source to destination using an auxiliary rod.

2. Rules:
   - Move only one disk at a time.
   - Only the top disk can be moved.
   - A larger disk cannot be placed on a smaller disk.

3. Recursive decomposition:
   a. Move n-1 disks from source to auxiliary.
   b. Move the largest disk from source to destination.
   c. Move n-1 disks from auxiliary to destination.

4. Base case:
   n == 0: No disk needs to be moved.

5. Recurrence relation:
   H(n) = 2 * H(n-1) + 1
   H(0) = 0

6. Minimum number of moves:
   H(n) = 2^n - 1

7. Complexity:
   Time:  O(2^n)
   Space: O(n) auxiliary recursion stack.

8. Core recursion lesson:
   Trust the function to solve the smaller problem.
   Solve the current largest-disk move.
   Then solve the remaining smaller problem.

9. Work placement:
   First recursive call -> Current move -> Second recursive call.
*/
