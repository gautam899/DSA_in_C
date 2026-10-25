#include <iostream>

class TreeNode
{
public:
    int val;
    TreeNode *left = nullptr;
    TreeNode *right = nullptr;

    TreeNode()
    {
        val = 0;
    }

    TreeNode(int _val)
    {
        val = _val;
    }

    TreeNode(int _val, TreeNode *_left, TreeNode *_right)
    {
        val = _val;
        left = _left;
        right = _right;
    }
};

class Solution
{
public:
    TreeNode *dfs(TreeNode *root, int val)
    {
        if (!root)
            return new TreeNode(val);

        if (root->val > val)
        {
            root->left = dfs(root->left, val);
        }
        else if (root->val < val)
        {
            root->right = dfs(root->right, val);
        }
        return root;
    }
    TreeNode *insertIntoBST(TreeNode *root, int val)
    {
        if (!root)
        {
            return new TreeNode(val);
        }
        return dfs(root, val);
    }
};

int main()
{
    // TODO: Create a BST and call the function insertIntoBST
}