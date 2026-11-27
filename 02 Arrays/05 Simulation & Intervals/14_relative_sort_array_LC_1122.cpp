
#include <iostream>
#include <vector>
using namespace std;

/*
Problem:
Relative Sort Array - LeetCode 1122

Pattern:
Frequency Array + Custom Ordering

Approach:

1. Create a frequency array of size 1001.
2. Count the frequency of every element in arr1.
3. Traverse arr2 in its given order.
4. Add each element to the answer according to its frequency.
5. Decrease its frequency after adding it.
6. Traverse the frequency array in ascending order.
7. Add all remaining elements to the answer.

Core Idea:

arr2 defines the priority order.

Elements present in arr2:
Follow arr2 ordering.

Elements absent from arr2:
Follow ascending numerical ordering.

Time Complexity:
O(n + m + U)

Auxiliary Space:
O(U)

n = arr1 size
m = arr2 size
U = maximum possible value (1000)

Learning:
1. Frequency Counting
2. Direct Addressing
3. Custom Ordering
4. Frequency Consumption
*/

vector<int> relativeSortArray(
    vector<int> &arr1,
    vector<int> &arr2)
{
    vector<int> freq(1001, 0);

    for (int x : arr1)
    {
        freq[x]++;
    }

    vector<int> answer;
    answer.reserve(arr1.size());

    for (int x : arr2)
    {
        while (freq[x] > 0)
        {
            answer.push_back(x);
            freq[x]--;
        }
    }

    for (int value = 0; value <= 1000; value++)
    {
        while (freq[value] > 0)
        {
            answer.push_back(value);
            freq[value]--;
        }
    }

    return answer;
}

/*
Example:

Input:

arr1 = [2,3,1,3,2,4,6,7,9,2,19]

arr2 = [2,1,4,3,9,6]


Step 1: Frequency Counting

Value    Frequency

1        1
2        3
3        2
4        1
6        1
7        1
9        1
19       1


Step 2: Follow arr2 Ordering

arr2 = [2,1,4,3,9,6]

For 2:
Add 2 three times.

For 1:
Add 1 one time.

For 4:
Add 4 one time.

For 3:
Add 3 two times.

For 9:
Add 9 one time.

For 6:
Add 6 one time.


Current Answer:

[2,2,2,1,4,3,3,9,6]


Step 3: Remaining Elements

Remaining values:
7, 19

Add them in ascending order.


Final Answer:

[2,2,2,1,4,3,3,9,6,7,19]


Why Do We Decrease Frequency?

After placing an element in the answer,
its frequency must decrease.

Otherwise, the second traversal would
add the same elements again.

Frequency becomes zero when all occurrences
of that value have been consumed.


Pattern Recognition:

Use this technique when:

1. Element frequencies matter.
2. A custom ordering is given.
3. Remaining elements need natural sorting.
4. Values belong to a bounded range.


Complexity Analysis:

Frequency Counting:
O(n)

Processing arr2:
O(n)

Scanning the frequency array:
O(U + n)

Total Time:
O(n + m + U)

Auxiliary Space:
O(U) for the frequency array.

Output Space:
O(n)


Edge Cases:

1. arr1 contains only one element.
2. arr2 contains every distinct element.
3. Some elements of arr1 are absent from arr2.
4. Duplicate elements occur frequently.
5. arr1 and arr2 contain the same distinct values.
6. arr2 is empty.


Common Mistakes:

1. Sorting the entire arr1 directly.
   This destroys the custom ordering.

2. Processing the frequency array before arr2.
   Priority order would be lost.

3. Forgetting to decrease frequencies.
   This causes duplicate insertion.

4. Forgetting remaining elements.
   Every arr1 element must appear in the answer.

5. Assuming the frequency array works for
   arbitrary large or negative values.


Revision Notes:

Step 1:
Count frequencies.

Step 2:
Follow arr2 order.

Step 3:
Consume frequencies.

Step 4:
Scan remaining values in ascending order.

Core Formula:

freq[x]++

Then:

while (freq[x] > 0)
{
    answer.push_back(x);
    freq[x]--;
}

Remember:
Frequency Array + Custom Ordering.
*/

int main()
{
    vector<int> arr1 =
        {
            2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19};

    vector<int> arr2 =
        {
            2, 1, 4, 3, 9, 6};

    vector<int> answer = relativeSortArray(arr1, arr2);

    for (int x : answer)
    {
        cout << x << " ";
    }

    cout << '\n';

    return 0;
}
