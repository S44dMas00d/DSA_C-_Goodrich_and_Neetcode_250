#include <iostream>
#include <map>
#include <set>
#include <unordered_map>
#include <utility>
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
    void isCompleteTreeHelper(TreeNode* node, int depth, vector<vector<TreeNode*>>& node_vec)
    {
        if (depth >= static_cast<int>(node_vec.size())) {
            node_vec.push_back({});
        }
        if (!node) {
            // if (depth < static_cast<int>(node_vec.size())
            //     && (node_vec[depth].size() <= 0 || node_vec[depth][0] != nullptr)) {
            // }
            node_vec[depth].push_back(nullptr);
            return;
        }
        node_vec[depth].push_back(node);
        isCompleteTreeHelper(node->left, depth + 1, node_vec);
        isCompleteTreeHelper(node->right, depth + 1, node_vec);
        return;
    }

    // LESSON:
    // Try to look at it from an eagle eye view and figure out the wider
    // rule or pattern, for example:
    // The pairs are what make old approach hard to patch. You can replace
    // the whole scan with one rule applied to every level in order: once
    // you’ve seen a null, no non-null node may appear after it.
    bool isCompleteTree(TreeNode* root)
    {
        vector<vector<TreeNode*>> node_vec;
        isCompleteTreeHelper(root, 0, node_vec);
        bool seenNull = false;
        for (auto& level : node_vec) {
            for (TreeNode* n : level) {
                if (!n) {
                    seenNull = true;
                } else if (seenNull) {
                    return false;
                }
            }
        }
        return true;
    }

    bool isCompleteTreeWrongApproach(TreeNode* root)
    {
        vector<vector<TreeNode*>> node_vec;
        isCompleteTreeHelper(root, 0, node_vec);
        // vector<TreeNode*>& last_level = node_vec.back();
        vector<TreeNode*>& second_last_level = node_vec.at(node_vec.size() - 2);
        int second_level_len = static_cast<int>(second_last_level.size());
        int i = second_level_len - 1;
        bool isComplete = true;
        // while (i >= 1) {
        //     if (second_last_level[i] == nullptr) {
        //         i--;
        //         continue;
        //     }
        //     break;
        // }
        if (i == 0) {
            return isComplete;
        }
        // if (second_level_len == 1) {
        //     return isComplete;
        // }
        while (i >= 1) {
            TreeNode* prev = second_last_level[i - 1];
            TreeNode* curr = second_last_level[i];
            if (prev == nullptr && curr == nullptr) {
                i -= 2;
                continue;
            }
            if (prev == nullptr && curr != nullptr) {
                isComplete = false;
                break;
            }
            if ((i == 1) && prev != nullptr && curr == nullptr) {
                isComplete = false;
                break;
            }
            if ((i != second_level_len - 1) && prev != nullptr && curr == nullptr) {
                isComplete = false;
                break;
            }
            i -= 2;
        }
        return isComplete;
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

    TreeNode* root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    root->right->left = new TreeNode(6);
    root->right->right = nullptr;

    // root->right->left = nullptr;
    // root->right->right = new TreeNode(7);

    // bool res = Sol.isCompleteTree(root);
    // cout << res << endl;

    TreeNode* root2 = new TreeNode(1);

    root2->left = nullptr;
    root2->right = new TreeNode(2);

    // bool res2 = Sol.isCompleteTree(root2);
    // cout << res2 << endl;

    TreeNode* root3 = new TreeNode(1);

    root3->left = new TreeNode(2);
    root3->right = new TreeNode(3);

    root3->left->left = new TreeNode(5);

    root3->right->left = new TreeNode(7);
    root3->right->right = new TreeNode(8);

    bool res3 = Sol.isCompleteTree(root3);
    cout << res3 << endl;

    TreeNode* root4 = new TreeNode(1);

    root4->left = new TreeNode(2);
    root4->right = new TreeNode(3);

    root4->left->left = new TreeNode(5);

    // bool res4 = Sol.isCompleteTree(root4);
    // cout << res4 << endl;

    // vector<int> res;
    // Sol.preorderPrint(resRootNode, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    return 0;
}