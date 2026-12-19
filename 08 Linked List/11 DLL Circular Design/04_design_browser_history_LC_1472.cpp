
#include <iostream>
#include <string>
using namespace std;

/*
QUESTION:
Design a Browser History system using a Doubly Linked List.

Each node stores a URL and maintains:
- prev: Previous webpage
- next: Next webpage

OPERATIONS:

1. visit(url):
   Visit a new URL.
   Clear all forward history.

2. back(steps):
   Move backward by given steps.

3. forward(steps):
   Move forward by given steps.

INPUT:
homepage = Google

visit(YouTube)
visit(Amazon)
visit(LinkedIn)
back(1)
back(1)
forward(1)
visit(Netflix)
forward(2)

OUTPUT:
Back 1: Amazon
Back 1: YouTube
Forward 1: Amazon
Forward 2: Netflix

KEY IDEA:
Doubly Linked List + Current Pointer
*/

// Step 1: Create Browser History
class BrowserHistory
{
private:
    // Step 2: Create Node
    struct Node
    {
        string url;

        Node *prev;
        Node *next;

        Node(string u)
        {
            url = u;
            prev = nullptr;
            next = nullptr;
        }
    };

    Node *current;

public:
    // Step 3: Constructor
    BrowserHistory(string homepage)
    {
        current = new Node(homepage);
    }

    // Step 4: Visit New URL
    void visit(string url)
    {
        // Delete all forward history
        Node *temp = current->next;

        while (temp != nullptr)
        {
            Node *nextNode = temp->next;

            delete temp;

            temp = nextNode;
        }

        // Disconnect old forward history
        current->next = nullptr;

        // Create and connect new node
        Node *newNode = new Node(url);

        newNode->prev = current;
        current->next = newNode;

        current = newNode;
    }

    // Step 5: Move Backward
    string back(int steps)
    {
        while (steps > 0 && current->prev != nullptr)
        {
            current = current->prev;
            steps--;
        }

        return current->url;
    }

    // Step 6: Move Forward
    string forward(int steps)
    {
        while (steps > 0 && current->next != nullptr)
        {
            current = current->next;
            steps--;
        }

        return current->url;
    }

    // Step 7: Destructor
    ~BrowserHistory()
    {
        // Reach the first node
        while (current->prev != nullptr)
        {
            current = current->prev;
        }

        // Delete entire linked list
        while (current != nullptr)
        {
            Node *nextNode = current->next;

            delete current;

            current = nextNode;
        }
    }
};

// Step 8: Main Function
int main()
{
    BrowserHistory browser("Google");

    browser.visit("YouTube");
    browser.visit("Amazon");
    browser.visit("LinkedIn");

    cout << "Back 1: "
         << browser.back(1) << endl;

    cout << "Back 1: "
         << browser.back(1) << endl;

    cout << "Forward 1: "
         << browser.forward(1) << endl;

    browser.visit("Netflix");

    cout << "Forward 2: "
         << browser.forward(2) << endl;

    return 0;
}

/*
DRY RUN:

STEP 1: Initialize Browser

BrowserHistory browser("Google");

Google

current = Google


STEP 2: Visit YouTube

visit("YouTube");

Google <-> YouTube

current = YouTube


STEP 3: Visit Amazon

visit("Amazon");

Google <-> YouTube <-> Amazon

current = Amazon


STEP 4: Visit LinkedIn

visit("LinkedIn");

Google <-> YouTube <-> Amazon <-> LinkedIn

current = LinkedIn


STEP 5: back(1)

Move current one step backward.

LinkedIn -> Amazon

Output: Amazon

current = Amazon


STEP 6: back(1)

Move current one step backward.

Amazon -> YouTube

Output: YouTube

current = YouTube


STEP 7: forward(1)

Move current one step forward.

YouTube -> Amazon

Output: Amazon

current = Amazon


STEP 8: visit("Netflix")

Current page = Amazon.

Forward history:
LinkedIn

Delete LinkedIn because visiting a new page
clears all forward history.

Connect Netflix after Amazon.

Google <-> YouTube <-> Amazon <-> Netflix

current = Netflix


STEP 9: forward(2)

Netflix has no next node.

Therefore, current cannot move forward.

Output: Netflix


FINAL OUTPUT:

Back 1: Amazon
Back 1: YouTube
Forward 1: Amazon
Forward 2: Netflix


COMPLEXITY:

Let k = number of steps and f = number of forward
history nodes that must be deleted.

1. visit(url):
   Time: O(f)
   Creating and connecting a node takes O(1).
   Deleting forward history takes O(f).

2. back(steps):
   Time: O(min(steps, available backward nodes))

3. forward(steps):
   Time: O(min(steps, available forward nodes))

4. Space:
   O(n), where n is the number of stored pages.

KEY CONCEPTS:

1. Doubly Linked List allows movement in both directions.

2. current always points to the currently visited page.

3. prev represents backward history.

4. next represents forward history.

5. Visiting a new URL deletes all forward history.

6. Back and forward operations only move the current pointer.

7. Save nextNode before deleting a node to avoid losing
   access to the remaining linked list.
*/
