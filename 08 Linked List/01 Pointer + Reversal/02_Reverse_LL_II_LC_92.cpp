#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

Node *reverseBetween(Node *head, int left, int right)
{
    // Case 1: Empty list or no reversal needed
    if (head == nullptr || left == right)
    {
        return head;
    }

    // Step 1: Create dummy node
    Node *dummy = new Node(0);
    dummy->next = head;

    // Step 2: Move prev to the node just before left
    Node *prev = dummy;

    for (int i = 1; i < left; i++)
    {
        prev = prev->next;
    }

    // Step 3: curr points to the first node of the portion
    Node *curr = prev->next;

    // Step 4: Reverse using head insertion technique
    for (int i = 0; i < right - left; i++)
    {
        // Pick the node immediately after curr
        Node *next = curr->next;

        // Remove next from its current position
        curr->next = next->next;

        // Insert next at the beginning of the reversed portion
        next->next = prev->next;

        // Connect previous part with the newly inserted node
        prev->next = next;
    }

    // Step 5: Return actual head
    Node *newHead = dummy->next;

    delete dummy;

    return newHead;
}

void printList(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "NULL\n";
}

int main()
{
    Node *head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);

    int left = 2;
    int right = 4;

    cout << "Original List:\n";
    printList(head);

    head = reverseBetween(head, left, right);

    cout << "After Reversal:\n";
    printList(head);

    return 0;
}