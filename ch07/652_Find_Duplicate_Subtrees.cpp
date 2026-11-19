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
    struct ht_sum {
        int child_val_sum;
        int id;
        int height;
    };

    map<tuple<int, int, int>, int> id_of;

    ht_sum height_and_child_sum(TreeNode* node)
    {
        if (!node) {
            return ht_sum { 0, 0, 0 };
        }
        ht_sum left_ht_sum = height_and_child_sum(node->left);
        ht_sum right_ht_sum = height_and_child_sum(node->right);
        ht_sum ret_ht_sum = ht_sum {
            // ((node->left ? node->left->val : 0) + (node->right ? node->right->val : 0)),
            left_ht_sum.child_val_sum + right_ht_sum.child_val_sum + node->val,
            ((node->left ? node->left->val : 0) + (node->right ? node->right->val : 0) + node->val),
            max(left_ht_sum.height + 1, right_ht_sum.height + 1),
        };
        return ret_ht_sum;
    }

    ht_sum height_and_child_sum(TreeNode* node, multimap<int, pair<TreeNode*, int>, std::greater<int>>& node_child_sum_map)
    {
        if (!node) {
            return ht_sum { 0, 0, 0 };
        }
        ht_sum left_ht_sum = height_and_child_sum(node->left, node_child_sum_map);
        ht_sum right_ht_sum = height_and_child_sum(node->right, node_child_sum_map);
        int id = id_of.emplace(make_tuple(node->val, left_ht_sum.id, right_ht_sum.id),
                          static_cast<int>(id_of.size()) + 1)
                     .first->second;
        ht_sum ret_ht_sum = ht_sum {
            left_ht_sum.child_val_sum + right_ht_sum.child_val_sum + node->val,
            id,
            max(left_ht_sum.height + 1, right_ht_sum.height + 1),
        };
        node_child_sum_map.emplace(id, pair { node, id });
        return ret_ht_sum;
    }

    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root)
    {
        // C++ has std::map, which automatically maintains its elements in sorted
        // key order as you insert them.
        // Bonus: You can also use std::greater<int> to sort in descending order:
        id_of.clear();
        multimap<int, pair<TreeNode*, int>, std::greater<int>> node_child_sum_map;
        ht_sum temp = height_and_child_sum(root, node_child_sum_map);
        vector<TreeNode*> resVec {};
        auto it = node_child_sum_map.begin();
        while (it != node_child_sum_map.end()) {
            auto range = node_child_sum_map.equal_range(it->first);
            if (distance(range.first, range.second) > 1) {
                resVec.push_back(range.first->second.first);
            }
            it = range.second;
        }
        return resVec;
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

    root->right->left = new TreeNode(2);
    root->right->right = new TreeNode(4);

    root->right->left->left = new TreeNode(4);

    vector<TreeNode*> resVec = Sol.findDuplicateSubtrees(root);
    cout << resVec.size() << endl;

    // Solution::ht_sum res = Sol.height_and_child_sum(root);
    // cout << res.child_val_sum << " - " << res.height << endl;

    // vector<int> res;
    // Sol.preorderPrint(resRootNode, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    return 0;
}