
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
private:
    // Reverse the right boundary from 'from' to 'to'.
    void reverseBoundary(TreeNode *from, TreeNode *to)
    {
        if (from == to)
        {
            return;
        }

        TreeNode *prev = nullptr;
        TreeNode *curr = from;

        while (prev != to)
        {
            TreeNode *next = curr->right;
            curr->right = prev;
            prev = curr;
            curr = next;
        }
    }

    // Process the boundary in reverse order, then restore it.
    void collectBoundary(
        TreeNode *from,
        TreeNode *to,
        vector<int> &ans)
    {
        reverseBoundary(from, to);

        TreeNode *curr = to;

        while (true)
        {
            ans.push_back(curr->val);

            if (curr == from)
            {
                break;
            }

            curr = curr->right;
        }

        reverseBoundary(to, from);
    }

public:
    vector<int> postorderTraversal(TreeNode *root)
    {
        vector<int> ans;

        if (root == nullptr)
        {
            return ans;
        }

        TreeNode *dummy = new TreeNode(-1);
        dummy->left = root;

        TreeNode *curr = dummy;

        while (curr != nullptr)
        {

            // Case 1: No left child
            if (curr->left == nullptr)
            {
                curr = curr->right;
            }

            else
            {
                TreeNode *predecessor = curr->left;

                // Find rightmost node in left subtree
                while (predecessor->right != nullptr &&
                       predecessor->right != curr)
                {
                    predecessor = predecessor->right;
                }

                // Create temporary thread
                if (predecessor->right == nullptr)
                {
                    predecessor->right = curr;
                    curr = curr->left;
                }

                // Thread already exists
                else
                {
                    // Process left subtree's right boundary
                    collectBoundary(
                        curr->left,
                        predecessor,
                        ans);

                    // Remove temporary thread
                    predecessor->right = nullptr;

                    curr = curr->right;
                }
            }
        }

        delete dummy;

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

    vector<int> ans = sol.postorderTraversal(root);

    cout << "Morris Postorder: ";

    for (int x : ans)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}
