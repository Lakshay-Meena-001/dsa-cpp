
#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

struct TreeNode
{
    int data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int val)
        : data(val), left(nullptr), right(nullptr) {}
};

// 1. Search
bool search(TreeNode *root, int target)
{

    if (root == nullptr)
    {
        return false;
    }

    if (root->data == target)
    {
        return true;
    }

    return search(root->left, target) ||
           search(root->right, target);
}

// 2. Insert using level order
void insert(TreeNode *&root, int value)
{

    TreeNode *newNode = new TreeNode(value);

    if (root == nullptr)
    {
        root = newNode;
        return;
    }

    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {

        TreeNode *current = q.front();
        q.pop();

        if (current->left == nullptr)
        {
            current->left = newNode;
            return;
        }

        q.push(current->left);

        if (current->right == nullptr)
        {
            current->right = newNode;
            return;
        }

        q.push(current->right);
    }
}

// 3. Delete using deepest rightmost replacement
void deleteNode(TreeNode *&root, int target)
{

    if (root == nullptr)
    {
        return;
    }

    queue<TreeNode *> q;
    q.push(root);

    TreeNode *targetNode = nullptr;
    TreeNode *deepestNode = nullptr;
    TreeNode *deepestParent = nullptr;

    while (!q.empty())
    {

        TreeNode *current = q.front();
        q.pop();

        if (current->data == target && targetNode == nullptr)
        {
            targetNode = current;
        }

        if (current->left != nullptr)
        {
            deepestParent = current;
            deepestNode = current->left;
            q.push(current->left);
        }

        if (current->right != nullptr)
        {
            deepestParent = current;
            deepestNode = current->right;
            q.push(current->right);
        }
    }

    if (targetNode == nullptr)
    {
        return;
    }

    // Single-node tree
    if (deepestNode == nullptr)
    {
        delete root;
        root = nullptr;
        return;
    }

    targetNode->data = deepestNode->data;

    if (deepestParent->right == deepestNode)
    {
        deepestParent->right = nullptr;
    }
    else
    {
        deepestParent->left = nullptr;
    }

    delete deepestNode;
}

// 4. Size
int size(TreeNode *root)
{

    if (root == nullptr)
    {
        return 0;
    }

    return 1 + size(root->left) + size(root->right);
}

// 5. Height (measured in edges)
int height(TreeNode *root)
{

    if (root == nullptr)
    {
        return -1;
    }

    return 1 + max(
                   height(root->left),
                   height(root->right));
}

// Display preorder
void preorder(TreeNode *root)
{

    if (root == nullptr)
    {
        return;
    }

    cout << root->data << " ";

    preorder(root->left);
    preorder(root->right);
}

// Memory cleanup
void destroyTree(TreeNode *root)
{

    if (root == nullptr)
    {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}

int main()
{

    TreeNode *root = new TreeNode(10);

    root->left = new TreeNode(20);
    root->right = new TreeNode(30);

    root->left->left = new TreeNode(40);
    root->left->right = new TreeNode(50);

    cout << "Initial tree: ";
    preorder(root);

    cout << "\nSearch 50: "
         << (search(root, 50) ? "Found" : "Not Found");

    cout << "\nSize: " << size(root);
    cout << "\nHeight: " << height(root);

    insert(root, 60);

    cout << "\nAfter insertion: ";
    preorder(root);

    deleteNode(root, 20);

    cout << "\nAfter deletion: ";
    preorder(root);

    cout << "\nFinal size: " << size(root);
    cout << "\nFinal height: " << height(root);

    destroyTree(root);
    root = nullptr;

    return 0;
}
