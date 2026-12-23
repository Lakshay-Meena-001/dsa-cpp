
#include <iostream>
using namespace std;

struct TreeNode
{
    int data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Recursively release all dynamically allocated nodes.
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

    // Step 1: Create root
    TreeNode *root = new TreeNode(10);

    // Step 2: Create and connect children
    root->left = new TreeNode(20);
    root->right = new TreeNode(30);

    root->left->left = new TreeNode(40);
    root->left->right = new TreeNode(50);

    // Step 3: Access node values
    cout << "Root: " << root->data << '\n';
    cout << "Left Child: " << root->left->data << '\n';
    cout << "Right Child: " << root->right->data << '\n';

    cout << "Left-Left Child: "
         << root->left->left->data << '\n';

    cout << "Left-Right Child: "
         << root->left->right->data << '\n';

    // Step 4: Release dynamically allocated memory
    destroyTree(root);
    root = nullptr;

    return 0;
}
