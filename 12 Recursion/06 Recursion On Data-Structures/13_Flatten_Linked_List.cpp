#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;
    Node *bottom;

    Node(int value)
    {
        data = value;
        next = nullptr;
        bottom = nullptr;
    }
};

// Merge two sorted bottom-linked lists
Node *merge(Node *a, Node *b)
{
    // Base cases
    if (a == nullptr)
        return b;

    if (b == nullptr)
        return a;

    // Choose smaller node
    if (a->data <= b->data)
    {
        a->bottom = merge(a->bottom, b);
        return a;
    }
    else
    {
        b->bottom = merge(a, b->bottom);
        return b;
    }
}

// Flatten the complete linked list
Node *flatten(Node *head)
{
    // Base case
    if (head == nullptr || head->next == nullptr)
        return head;

    // Flatten remaining lists
    Node *flattenedRest = flatten(head->next);

    // Merge current list with flattened remaining lists
    head = merge(head, flattenedRest);

    return head;
}

// Print flattened list using bottom pointer
void printFlattenedList(Node *head)
{
    Node *curr = head;

    while (curr != nullptr)
    {
        cout << curr->data << " ";

        curr = curr->bottom;
    }

    cout << endl;
}

// Delete all nodes using bottom pointer
void deleteFlattenedList(Node *head)
{
    while (head != nullptr)
    {
        Node *nextNode = head->bottom;

        delete head;

        head = nextNode;
    }
}

int main()
{
    // First vertical list
    Node *head = new Node(5);
    head->bottom = new Node(7);
    head->bottom->bottom = new Node(8);
    head->bottom->bottom->bottom = new Node(30);

    // Second vertical list
    head->next = new Node(10);
    head->next->bottom = new Node(20);

    // Third vertical list
    head->next->next = new Node(19);
    head->next->next->bottom = new Node(22);
    head->next->next->bottom->bottom = new Node(50);

    // Fourth vertical list
    head->next->next->next = new Node(28);
    head->next->next->next->bottom = new Node(35);
    head->next->next->next->bottom->bottom = new Node(40);
    head->next->next->next->bottom->bottom->bottom = new Node(45);

    Node *flattenedHead = flatten(head);

    cout << "Flattened Linked List: ";

    printFlattenedList(flattenedHead);

    deleteFlattenedList(flattenedHead);

    return 0;
}