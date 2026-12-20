
/*
File: 05_Two_Stacks_In_One_Array.cpp

Question:
Implement two independent stacks using a single fixed-size array.

Input:
Push operations for Stack 1 and Stack 2.

Output:
Display both stacks, perform pop and peek operations,
and display their sizes.

Approach:
- Stack 1 grows from left to right.
- Stack 2 grows from right to left.
- Both stacks share the available free space.
- Overflow occurs when top1 + 1 == top2.
*/

#include <iostream>
using namespace std;

class TwoStacks
{
private:
    static constexpr int CAPACITY = 10;

    int arr[CAPACITY];

    int top1;
    int top2;

public:
    // Constructor
    TwoStacks()
    {
        top1 = -1;
        top2 = CAPACITY;
    }

    // Check whether shared array is full
    bool isFull() const
    {
        return top1 + 1 == top2;
    }

    // Check whether Stack 1 is empty
    bool isEmpty1() const
    {
        return top1 == -1;
    }

    // Check whether Stack 2 is empty
    bool isEmpty2() const
    {
        return top2 == CAPACITY;
    }

    // Push into Stack 1
    bool push1(int value)
    {
        if (isFull())
        {
            return false;
        }

        arr[++top1] = value;
        return true;
    }

    // Push into Stack 2
    bool push2(int value)
    {
        if (isFull())
        {
            return false;
        }

        arr[--top2] = value;
        return true;
    }

    // Pop from Stack 1
    bool pop1(int &value)
    {
        if (isEmpty1())
        {
            return false;
        }

        value = arr[top1--];
        return true;
    }

    // Pop from Stack 2
    bool pop2(int &value)
    {
        if (isEmpty2())
        {
            return false;
        }

        value = arr[top2++];
        return true;
    }

    // Peek Stack 1
    bool peek1(int &value) const
    {
        if (isEmpty1())
        {
            return false;
        }

        value = arr[top1];
        return true;
    }

    // Peek Stack 2
    bool peek2(int &value) const
    {
        if (isEmpty2())
        {
            return false;
        }

        value = arr[top2];
        return true;
    }

    // Size of Stack 1
    int size1() const
    {
        return top1 + 1;
    }

    // Size of Stack 2
    int size2() const
    {
        return CAPACITY - top2;
    }

    // Display Stack 1 from top to bottom
    void displayStack1() const
    {
        cout << "Stack 1 (Top -> Bottom): ";

        if (isEmpty1())
        {
            cout << "Empty";
        }
        else
        {
            for (int i = top1; i >= 0; i--)
            {
                cout << arr[i] << " ";
            }
        }

        cout << endl;
    }

    // Display Stack 2 from top to bottom
    void displayStack2() const
    {
        cout << "Stack 2 (Top -> Bottom): ";

        if (isEmpty2())
        {
            cout << "Empty";
        }
        else
        {
            for (int i = top2; i < CAPACITY; i++)
            {
                cout << arr[i] << " ";
            }
        }

        cout << endl;
    }
};

int main()
{
    TwoStacks st;

    // Push into Stack 1
    st.push1(10);
    st.push1(20);
    st.push1(30);

    // Push into Stack 2
    st.push2(100);
    st.push2(200);
    st.push2(300);

    st.displayStack1();
    st.displayStack2();

    cout << "\nStack 1 Size: " << st.size1() << endl;
    cout << "Stack 2 Size: " << st.size2() << endl;

    // Peek operations
    int value;

    if (st.peek1(value))
    {
        cout << "\nStack 1 Top: " << value << endl;
    }

    if (st.peek2(value))
    {
        cout << "Stack 2 Top: " << value << endl;
    }

    // Pop operations
    if (st.pop1(value))
    {
        cout << "\nPopped from Stack 1: " << value << endl;
    }

    if (st.pop2(value))
    {
        cout << "Popped from Stack 2: " << value << endl;
    }

    st.displayStack1();
    st.displayStack2();

    // Test shared overflow
    cout << "\nTesting shared capacity:\n";

    while (st.push1(999))
    {
        cout << "Pushed into Stack 1\n";
    }

    if (!st.push2(888))
    {
        cout << "Stack 2 push failed: Shared array is full.\n";
    }

    return 0;
}

/*
========================= THEORY =========================

1. CORE PATTERN
   Two stacks share one fixed-size array.

2. MEMORY ORGANIZATION
   Stack 1:
   - Starts from index 0.
   - Grows towards right.
   - top1 initially = -1.

   Stack 2:
   - Starts from index CAPACITY - 1.
   - Grows towards left.
   - top2 initially = CAPACITY.

3. INVARIANTS
   - Stack 1 occupies indices [0, top1].
   - Stack 2 occupies indices [top2, CAPACITY - 1].
   - The region between them is free.
   - The two stacks never overlap.

4. OVERFLOW CONDITION
   top1 + 1 == top2

   Both stacks have consumed all available slots.

5. OPERATIONS
   Stack 1 Push: arr[++top1] = value
   Stack 2 Push: arr[--top2] = value

   Stack 1 Pop: value = arr[top1--]
   Stack 2 Pop: value = arr[top2++]

6. SIZE FORMULAS
   Stack 1 Size = top1 + 1
   Stack 2 Size = CAPACITY - top2

7. TIME COMPLEXITY
   Push 1: O(1)
   Push 2: O(1)
   Pop 1:  O(1)
   Pop 2:  O(1)
   Peek:   O(1)
   Size:   O(1)

   Display: O(N) in the worst case.

8. SPACE COMPLEXITY
   Array: O(N)
   Extra variables: O(1)

9. ADVANTAGES
   - Efficient memory utilization.
   - No fixed partition.
   - Both stacks dynamically share free space.
   - Constant-time basic operations.

10. LIMITATIONS
   - Total capacity remains fixed.
   - Combined pushes beyond capacity cause overflow.
   - This implementation supports exactly two stacks.

11. INTERVIEW OBSERVATIONS
   - Why use opposite directions?
   - Why is top2 initialized to CAPACITY?
   - Why is overflow checked using top1 + 1 == top2?
   - What happens when one stack is empty?
   - How does this improve over fixed partitioning?

=========================================================
*/
