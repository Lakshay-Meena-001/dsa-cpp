
#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct TreeNode
{
    int data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int val)
        : data(val), left(nullptr), right(nullptr) {}
};

TreeNode *buildTree(
    const vector<string> &preorder,
    int &index)
{
    // No token left
    if (index >= preorder.size())
    {
        return nullptr;
    }

    string token = preorder[index];
    index++;

    // Null child
    if (token == "N")
    {
        return nullptr;
    }

    // Create current node
    TreeNode *root = new TreeNode(stoi(token));

    // Build left subtree
    root->left = buildTree(preorder, index);

    // Build right subtree
    root->right = buildTree(preorder, index);

    return root;
}

void printPreorder(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }

    cout << root->data << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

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

    vector<string> input = {
        "10", "20", "N", "N", "30", "N", "N"};

    int index = 0;

    TreeNode *root = buildTree(input, index);

    cout << "Preorder: ";
    printPreorder(root);

    cout << '\n';

    destroyTree(root);
    root = nullptr;

    return 0;
}
