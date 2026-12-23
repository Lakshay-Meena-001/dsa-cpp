
/*
Question:
Perform Preorder Traversal of a Binary Tree.

Traversal:
Root -> Left -> Right

Input:
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Output:
1 2 4 5 3 6 7

Approach:
1. Check the base case.
2. Process the current node.
3. Recursively traverse the left subtree.
4. Recursively traverse the right subtree.
*/

#include <iostream>
#include <vector>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int x)
    {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

// Performs recursive preorder traversal.
void preorder(TreeNode *root, vector<int> &result)
{
    // Base Case:
    // Stop when the subtree is empty.
    if (root == nullptr)
    {
        return;
    }

    // Process current node first.
    result.push_back(root->val);

    // Traverse left subtree.
    preorder(root->left, result);

    // Traverse right subtree.
    preorder(root->right, result);
}

int main()
{
    // Construct binary tree.
    TreeNode *root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    vector<int> result;

    // Perform preorder traversal.
    preorder(root, result);

    // Print traversal.
    for (int value : result)
    {
        cout << value << " ";
    }

    cout << endl;

    return 0;
}

/*
Pattern Used:
DFS
Preorder Traversal
Tree Recursion
Root -> Left -> Right

Dry Run:

preorder(1)
    Process 1

    preorder(2)
        Process 2

        preorder(4)
            Process 4
            Left = NULL -> Return
            Right = NULL -> Return

        preorder(5)
            Process 5
            Left = NULL -> Return
            Right = NULL -> Return

    preorder(3)
        Process 3

        preorder(6)
            Process 6
            Return

        preorder(7)
            Process 7
            Return

Output:
1 2 4 5 3 6 7

Time Complexity:
O(N)

Every node is processed exactly once.

Auxiliary Space Complexity:
O(H)

H is the height of the tree.
Space is used by the recursive call stack.

Important Observations:
1. Current node is processed before children.
2. Left subtree is completed before right subtree.
3. Base case prevents infinite recursion.
4. A NULL child represents an empty subtree.
5. Processing position determines preorder.
*/
