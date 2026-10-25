#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>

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
    void parentDfs(TreeNode *root, std::unordered_map<int, int> &mp)
    {
        if (!root)
            return;
        parentDfs(root->left, mp);
        parentDfs(root->right, mp);

        if (root->left)
            mp[root->left->val] = root->val;
        if (root->right)
            mp[root->right->val] = root->val;
    }
    void createAdj(TreeNode *root, std::unordered_map<int, int> &mp,
                   std::vector<std::vector<int>> &adj)
    {
        if (!root)
            return;
        createAdj(root->left, mp, adj);
        createAdj(root->right, mp, adj);

        // If the node has a parent.
        if (mp.find(root->val) != mp.end())
        {
            adj[root->val].push_back(mp[root->val]); // parent
        }
        if (root->left)
            adj[root->val].push_back(root->left->val);
        if (root->right)
            adj[root->val].push_back(root->right->val);
    }
    std::vector<int> distanceK(TreeNode *root, TreeNode *target, int k)
    {
        // Map the node to its' parent.
        std::unordered_map<int, int> mp;
        TreeNode *temp = root;

        // Function to map the nodes to there parents.
        parentDfs(temp, mp);

        // Create an Ajacency List
        std::vector<std::vector<int>> adj(501);
        temp = root;
        createAdj(temp, mp, adj);

        // Perform a BFS traversal.
        std::vector<int> vis(501, 0);
        std::queue<int> q;
        q.push(target->val);
        int level = 0;
        while (!q.empty())
        {
            if (level == k)
                break;
            int size = q.size();
            for (int i = 0; i < size; i++)
            {
                int v = q.front();
                vis[v] = 1;
                q.pop();
                for (auto neighbor : adj[v])
                {
                    if (vis[neighbor] == 0)
                    {
                        q.push(neighbor);
                    }
                }
            }
            level++;
        }
        // At this point, all the node values in the queue are a distance k away from our target node.
        std::vector<int> ans;
        while (!q.empty())
        {
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }
};