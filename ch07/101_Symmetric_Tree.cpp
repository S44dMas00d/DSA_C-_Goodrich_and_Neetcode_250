#include <iostream>
#include <limits>
#include <optional>
#include <vector>

using namespace std;
// Definition for a Node.
// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode()
        : val(0)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x)
        : val(x)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x)
        , left(left)
        , right(right)
    {
    }
};

class Solution {
public:
    void sideTraverse(TreeNode* node, int level, bool isleft,
        vector<vector<optional<int>>>& nodes_vec)
    {
        if (!node) {
            if (level >= static_cast<int>(nodes_vec.size())) {
                nodes_vec.push_back({});
            }
            nodes_vec[level].push_back(std::nullopt);
            return;
        }
        if (level >= static_cast<int>(nodes_vec.size())) {
            nodes_vec.push_back({});
        }
        nodes_vec[level].push_back(node->val);
        sideTraverse(isleft ? node->left : node->right, level + 1, isleft, nodes_vec);
        sideTraverse(isleft ? node->right : node->left, level + 1, isleft, nodes_vec);
        return;
    }

    bool isSymmetric(TreeNode* root)
    {
        if ((root->left && !root->right)
            || (root->right && !root->left)) {
            return false;
        }
        if (!root->left && !root->right) {
            return true;
        }

        vector<vector<optional<int>>> left_nodes_vec;
        vector<vector<optional<int>>> right_nodes_vec;
        sideTraverse(root->left, 0, true, left_nodes_vec);
        sideTraverse(root->right, 0, false, right_nodes_vec);
        return left_nodes_vec == right_nodes_vec;
    }

    void preorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        res.push_back(node->val);
        preorderPrint(node->left, res);
        preorderPrint(node->right, res);
    }

    void postorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        postorderPrint(node->left, res);
        postorderPrint(node->right, res);
        res.push_back(node->val);
    }

    void inorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        inorderPrint(node->left, res);
        res.push_back(node->val);
        inorderPrint(node->right, res);
    }
};

int main()
{

    Solution Sol;

    TreeNode* root1 = new TreeNode(1);

    root1->left = new TreeNode(2);
    root1->right = new TreeNode(2);

    root1->left->left = new TreeNode(3);
    root1->left->right = new TreeNode(4);

    root1->right->left = new TreeNode(4);
    root1->right->right = new TreeNode(3);

    bool res = Sol.isSymmetric(root1);

    cout << res << endl;
    return 0;
}