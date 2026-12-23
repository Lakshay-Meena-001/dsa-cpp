
#include <iostream>
#include <queue>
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

TreeNode *buildTree(const vector<string> &values)
{

    // Empty input or null root
    if (values.empty() || values[0] == "N")
    {
        return nullptr;
    }

    // Create root
    TreeNode *root = new TreeNode(stoi(values[0]));

    queue<TreeNode *> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < values.size())
    {

        TreeNode *current = q.front();
        q.pop();

        // Process left child
        if (i < values.size() && values[i] != "N")
        {
            current->left = new TreeNode(stoi(values[i]));
            q.push(current->left);
        }
        i++;

        // Process right child
        if (i < values.size() && values[i] != "N")
        {
            current->right = new TreeNode(stoi(values[i]));
            q.push(current->right);
        }
        i++;
    }

    return root;
}

// Print tree in preorder to verify construction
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

    vector<string> values = {
        "10", "20", "30", "40", "50", "N", "60"};

    TreeNode *root = buildTree(values);

    cout << "Preorder: ";
    preorder(root);

    cout << '\n';

    destroyTree(root);
    root = nullptr;

    return 0;
}
