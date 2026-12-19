
/*
Question:
First term, common difference aur number of terms diye hain.
Complete Arithmetic Progression generate karo.

Input:
a = 2
d = 3
n = 5

Output:
2 5 8 11 14

Approach:
Start with first term.
Har next term mein common difference add karo.
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> generateAP(int firstTerm, int difference, int n)
{
    vector<int> ap;

    int currentTerm = firstTerm;

    for (int i = 0; i < n; i++)
    {
        ap.push_back(currentTerm);
        currentTerm += difference;
    }

    return ap;
}

int main()
{
    int firstTerm = 2;
    int difference = 3;
    int n = 5;

    vector<int> ap = generateAP(firstTerm, difference, n);

    for (int term : ap)
    {
        cout << term << " ";
    }

    return 0;
}

/*
Pattern Used:
Arithmetic Progression Generation.

Step-by-Step Algorithm:
1. Create an empty vector.
2. Start with the first term.
3. Repeat n times:
   - Add current term to the vector.
   - Add common difference to current term.
4. Return the generated AP.

Dry Run:
firstTerm = 2, difference = 3, n = 5

i = 0: Add 2, next term = 5
i = 1: Add 5, next term = 8
i = 2: Add 8, next term = 11
i = 3: Add 11, next term = 14
i = 4: Add 14, next term = 17

Generated AP:
2 5 8 11 14

Time Complexity: O(n)
Space Complexity: O(n)

Important:
- n = 0 gives an empty AP.
- Difference can be positive, negative or zero.
- Large values may cause integer overflow.

Learning:
Every AP element differs from its previous element
by a constant value called common difference.
*/
