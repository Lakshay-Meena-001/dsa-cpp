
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

class Solution
{
public:
    vector<int> preorderTraversal(TreeNode *root)
    {
        vector<int> ans;
        TreeNode *curr = root;

        while (curr != nullptr)
        {

            // Case 1: No left child
            if (curr->left == nullptr)
            {
                ans.push_back(curr->val);
                curr = curr->right;
            }

            // Case 2: Left child exists
            else
            {
                TreeNode *predecessor = curr->left;

                // Find rightmost node in left subtree
                while (predecessor->right != nullptr &&
                       predecessor->right != curr)
                {
                    predecessor = predecessor->right;
                }

                // Thread does not exist
                if (predecessor->right == nullptr)
                {
                    ans.push_back(curr->val);

                    predecessor->right = curr;
                    curr = curr->left;
                }

                // Thread already exists
                else
                {
                    predecessor->right = nullptr;
                    curr = curr->right;
                }
            }
        }

        return ans;
    }
};

int main()
{
    /*
              1
             / \
            2   3
           / \
          4   5
    */

    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    Solution sol;

    vector<int> ans = sol.preorderTraversal(root);

    cout << "Morris Preorder: ";

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
