
/*
File: 06_K_Stacks_In_One_Array.cpp

Question:
Implement K independent stacks using a single fixed-size array.

Input:
Number of stacks K, array capacity N,
and push/pop operations.

Output:
Independent stack operations with shared memory.

Approach:
- arr[] stores actual values.
- top[] stores the top index of every stack.
- next[] maintains stack links and free-list links.
- freeTop points to the first available free index.
*/

#include <iostream>
using namespace std;

class KStacks
{
private:
    int *arr;
    int *top;
    int *next;

    int capacity;
    int k;

    int freeTop;

public:
    // Constructor
    KStacks(int k, int capacity)
    {

        this->k = k;
        this->capacity = capacity;

        arr = new int[capacity];
        top = new int[k];
        next = new int[capacity];

        // All stacks initially empty
        for (int i = 0; i < k; i++)
        {
            top[i] = -1;
        }

        // Initialize free-list
        for (int i = 0; i < capacity - 1; i++)
        {
            next[i] = i + 1;
        }

        next[capacity - 1] = -1;

        // First free index
        freeTop = (capacity > 0) ? 0 : -1;
    }

    // Prevent accidental shallow copying
    KStacks(const KStacks &) = delete;
    KStacks &operator=(const KStacks &) = delete;

    // Destructor
    ~KStacks()
    {
        delete[] arr;
        delete[] top;
        delete[] next;
    }

    // Check whether all array slots are occupied
    bool isFull() const
    {
        return freeTop == -1;
    }

    // Check whether a particular stack is empty
    bool isEmpty(int stackNo) const
    {

        if (stackNo < 0 || stackNo >= k)
        {
            return true;
        }

        return top[stackNo] == -1;
    }

    // Push operation
    bool push(int stackNo, int value)
    {

        // Validate stack number
        if (stackNo < 0 || stackNo >= k)
        {
            return false;
        }

        // Check shared capacity
        if (isFull())
        {
            return false;
        }

        // Get first free index
        int i = freeTop;

        // Move freeTop to next free index
        freeTop = next[i];

        // Store value
        arr[i] = value;

        // Link new element to previous stack top
        next[i] = top[stackNo];

        // Update stack top
        top[stackNo] = i;

        return true;
    }

    // Pop operation
    bool pop(int stackNo, int &value)
    {

        // Validate stack number
        if (stackNo < 0 || stackNo >= k)
        {
            return false;
        }

        // Check stack underflow
        if (isEmpty(stackNo))
        {
            return false;
        }

        // Get current top index
        int i = top[stackNo];

        // Move top to previous element
        top[stackNo] = next[i];

        // Retrieve value
        value = arr[i];

        // Return index to free-list
        next[i] = freeTop;

        freeTop = i;

        return true;
    }

    // Peek operation
    bool peek(int stackNo, int &value) const
    {

        if (stackNo < 0 || stackNo >= k)
        {
            return false;
        }

        if (isEmpty(stackNo))
        {
            return false;
        }

        value = arr[top[stackNo]];

        return true;
    }

    // Get size of a particular stack
    int size(int stackNo) const
    {

        if (stackNo < 0 || stackNo >= k)
        {
            return -1;
        }

        int count = 0;
        int current = top[stackNo];

        while (current != -1)
        {
            count++;
            current = next[current];
        }

        return count;
    }

    // Display a particular stack
    void display(int stackNo) const
    {

        if (stackNo < 0 || stackNo >= k)
        {
            cout << "Invalid stack number\n";
            return;
        }

        cout << "Stack " << stackNo << " (Top -> Bottom): ";

        int current = top[stackNo];

        if (current == -1)
        {
            cout << "Empty";
        }

        while (current != -1)
        {
            cout << arr[current] << " ";
            current = next[current];
        }

        cout << endl;
    }
};

int main()
{

    KStacks st(3, 10);

    // Push operations
    st.push(0, 100);
    st.push(1, 200);
    st.push(0, 300);
    st.push(2, 500);
    st.push(1, 400);

    // Display stacks
    st.display(0);
    st.display(1);
    st.display(2);

    // Peek
    int value;

    if (st.peek(0, value))
    {
        cout << "\nStack 0 Top: " << value << endl;
    }

    // Size
    cout << "Stack 0 Size: " << st.size(0) << endl;
    cout << "Stack 1 Size: " << st.size(1) << endl;
    cout << "Stack 2 Size: " << st.size(2) << endl;

    // Pop
    if (st.pop(0, value))
    {
        cout << "\nPopped from Stack 0: " << value << endl;
    }

    // Display after pop
    st.display(0);

    // Test empty and full conditions
    cout << "\nIs array full? "
         << (st.isFull() ? "Yes" : "No") << endl;

    cout << "Is Stack 2 empty? "
         << (st.isEmpty(2) ? "Yes" : "No") << endl;

    return 0;
}

/*
========================= THEORY =========================

1. CORE PATTERN

   K independent stacks share one array.

2. THREE ARRAYS

   arr[N]:
   Stores actual stack values.

   top[K]:
   Stores top index of each individual stack.

   next[N]:
   Stores either:
   - Previous element's index for occupied slots.
   - Next free index for unoccupied slots.

3. ADDITIONAL VARIABLE

   freeTop:
   Points to the first available free index.

4. INITIALIZATION

   top[i] = -1 for every stack.

   next[i] = i + 1.

   next[N - 1] = -1.

   freeTop = 0 (when N > 0).

5. PUSH

   - Check freeTop == -1.
   - Take index i = freeTop.
   - Advance freeTop = next[i].
   - Store arr[i] = value.
   - Link next[i] = top[stackNo].
   - Update top[stackNo] = i.

6. POP

   - Check top[stackNo] == -1.
   - Take i = top[stackNo].
   - Update top[stackNo] = next[i].
   - Retrieve arr[i].
   - Link next[i] = freeTop.
   - Update freeTop = i.

7. INVARIANTS

   - Every occupied index belongs to exactly one stack.
   - Every free index belongs to the free-list.
   - No index is simultaneously occupied and free.
   - Every stack has its own independent top.
   - freeTop == -1 means no free slot remains.

8. TIME COMPLEXITY

   Push: O(1)
   Pop:  O(1)
   Peek: O(1)
   IsEmpty: O(1)
   IsFull: O(1)
   Size: O(S), where S is the number of elements
         currently in the requested stack.
   Display: O(S).

9. SPACE COMPLEXITY

   arr[N]  = O(N)
   top[K]  = O(K)
   next[N] = O(N)

   Total = O(N + K).

10. ADVANTAGES

   - Supports K stacks using one shared array.
   - No fixed partitioning.
   - Efficient reuse of popped indices.
   - O(1) push and pop.
   - Memory is shared among all stacks.

11. LIMITATIONS

   - Total capacity remains fixed.
   - More complex than a normal stack.
   - Requires extra next[] and top[] arrays.
   - Dynamic resizing is not implemented.

12. INTERVIEW FOLLOW-UPS

   - Why do we need next[]?
   - Why is freeTop necessary?
   - Why is next[] used for two purposes?
   - Why does pop return an index to free-list?
   - Why is push O(1)?
   - How does this differ from two stacks in one array?

=========================================================
*/
