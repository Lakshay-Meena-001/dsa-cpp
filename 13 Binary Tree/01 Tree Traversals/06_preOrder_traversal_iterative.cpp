
/*
Question:
Perform Iterative Preorder Traversal
of a Binary Tree.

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
1. Create an empty stack.
2. Push root into the stack.
3. While stack is not empty:
   a. Pop the top node.
   b. Process the node.
   c. Push right child if it exists.
   d. Push left child if it exists.
*/

#include <iostream>
#include <vector>
#include <stack>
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

vector<int> preorderTraversal(TreeNode *root)
{
    vector<int> result;

    // Empty tree.
    if (root == nullptr)
    {
        return result;
    }

    stack<TreeNode *> st;

    // Start traversal from root.
    st.push(root);

    while (!st.empty())
    {
        // Get and remove the top node.
        TreeNode *current = st.top();
        st.pop();

        // Process current node.
        result.push_back(current->val);

        // Push right child first.
        if (current->right != nullptr)
        {
            st.push(current->right);
        }

        // Push left child second.
        if (current->left != nullptr)
        {
            st.push(current->left);
        }
    }

    return result;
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

    vector<int> result = preorderTraversal(root);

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
Iterative DFS
Explicit Stack
LIFO

Dry Run:

Initial:
Stack = [1]
Result = []

Step 1:
Pop 1
Result = [1]
Push 3, then 2.

Stack = [3, 2]

Step 2:
Pop 2
Result = [1, 2]
Push 5, then 4.

Stack = [3, 5, 4]

Step 3:
Pop 4
Result = [1, 2, 4]

Stack = [3, 5]

Step 4:
Pop 5
Result = [1, 2, 4, 5]

Stack = [3]

Step 5:
Pop 3
Result = [1, 2, 4, 5, 3]
Push 7, then 6.

Stack = [7, 6]

Step 6:
Pop 6

Step 7:
Pop 7

Final Output:
1 2 4 5 3 6 7

Time Complexity:
O(N)

Every node is pushed and popped once.

Auxiliary Space Complexity:
O(N) worst case.

The explicit stack can hold O(N) nodes
in the worst case.

Important Observations:
1. Explicit stack replaces recursive calls.
2. Right child is pushed before left child.
3. LIFO ensures left is processed first.
4. Empty tree returns an empty vector.
5. No recursive calls are used.
*/
