
/*
Question:
Allocate books among m students such that:
1. Every student gets at least one book.
2. Each book is allocated to exactly one student.
3. Book allocation must be contiguous.
4. The maximum pages assigned to a student is minimized.

Input:
pages = {12, 34, 67, 90}
m = 2

Output:
113

Approach:
1. Search space ranges from maximum book pages to total pages.
2. Use a greedy feasibility function to check a page limit.
3. If allocation is possible, search for a smaller limit.
4. Otherwise, search for a larger limit.
5. Return the smallest feasible maximum workload.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Checks whether books can be allocated within the page limit.
bool canAllocate(vector<int>& pages, int students, long long maxPages)
{
    int requiredStudents = 1;
    long long currentPages = 0;

    for (int bookPages : pages)
    {
        // A single book cannot exceed the allowed limit.
        if (bookPages > maxPages)
        {
            return false;
        }

        if (currentPages + bookPages <= maxPages)
        {
            currentPages += bookPages;
        }
        else
        {
            requiredStudents++;
            currentPages = bookPages;
        }

        // More students are required than available.
        if (requiredStudents > students)
        {
            return false;
        }
    }

    return true;
}

// Finds the minimum possible maximum pages.
long long allocateBooks(vector<int>& pages, int students)
{
    int n = pages.size();

    // Every student must receive at least one book.
    if (students > n || students <= 0)
    {
        return -1;
    }

    long long low = *max_element(pages.begin(), pages.end());
    long long high = 0;

    for (int bookPages : pages)
    {
        high += bookPages;
    }

    long long answer = -1;

    while (low <= high)
    {
        long long mid = low + (high - low) / 2;

        if (canAllocate(pages, students, mid))
        {
            answer = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return answer;
}

int main()
{
    vector<int> pages = {12, 34, 67, 90};
    int students = 2;

    cout << "Minimum Maximum Pages: "
         << allocateBooks(pages, students) << endl;

    return 0;
}

/*
Pattern Used:
Binary Search on Answer - Minimize Maximum - First True.

Step-by-Step Algorithm:
1. Check whether students <= number of books.
2. Set low to the maximum book pages.
3. Set high to the sum of all book pages.
4. Calculate mid using the safe midpoint formula.
5. Check whether allocation is possible within mid pages.
6. If feasible:
   - Store mid as the current answer.
   - Search the smaller half.
7. If infeasible:
   - Search the larger half.
8. Return the minimum feasible maximum workload.

Dry Run:
pages = {12, 34, 67, 90}
students = 2

Initial:
low = 90
high = 203
answer = -1

Iteration 1:
mid = 146

Student 1: 12 + 34 + 67 = 113
Student 2: 90

Required students = 2
Feasible.

answer = 146
high = 145

Iteration 2:
low = 90, high = 145
mid = 117

Student 1: 12 + 34 + 67 = 113
Student 2: 90

Required students = 2
Feasible.

answer = 117
high = 116

Iteration 3:
low = 90, high = 116
mid = 103

Student 1: 12 + 34 = 46
Student 2: 67
Student 3: 90

Required students = 3
Not feasible.

low = 104

Iteration 4:
low = 104, high = 116
mid = 110

Student 1: 12 + 34 = 46
Student 2: 67
Student 3: 90

Required students = 3
Not feasible.

low = 111

Iteration 5:
low = 111, high = 116
mid = 113

Student 1: 12 + 34 + 67 = 113
Student 2: 90

Required students = 2
Feasible.

answer = 113
high = 112

Now low > high, so Binary Search stops.

Final Answer = 113

Time Complexity:
O(n * log(S - M + 1))

n = number of books.
S = sum of all pages.
M = maximum pages in a single book.

Space Complexity:
O(1) auxiliary space.

Important:
1. Books must be allocated contiguously.
2. Every student must receive at least one book.
3. A single book cannot exceed the maximum page limit.
4. Use long long for page sums and Binary Search bounds.
5. For students > books, return -1.

Learning:
When a problem asks to minimize the maximum workload
under contiguous allocation, think about:
- Greedy feasibility checking.
- Binary Search on Answer.
- First True boundary.
*/
