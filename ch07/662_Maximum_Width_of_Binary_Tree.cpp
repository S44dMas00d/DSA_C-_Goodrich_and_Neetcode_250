#include <iostream>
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
private:
public:
    struct level_info {
        TreeNode* first_num;
        TreeNode* last_num;
        int nulls_since_first;
        int nulls_since_last;
        int nums_since_first;
    };

    void levels_arr_check(int& max_depth, vector<vector<TreeNode*>>& levels_ptr_arr)
    {
        if (max_depth >= static_cast<int>(levels_ptr_arr.size())) {
            levels_ptr_arr.push_back({});
        }
        return;
    }

    void levels_arr_check_3(int& max_depth, vector<level_info>& levels_ptr_arr)
    {
        if (max_depth >= static_cast<int>(levels_ptr_arr.size())) {
            levels_ptr_arr.push_back(level_info { nullptr, nullptr, 0, 0, 0 });
        }
        return;
    }

    void levelBuildHelper(TreeNode* par_node, bool node_was_left, TreeNode* node, int& last_depth, int depth,
        int& max_depth, vector<vector<TreeNode*>>& levels_ptr_arr)
    {
        if (!node) {
            if (depth > max_depth) {
                return;
            }
            TreeNode* new_false_node = new TreeNode(200);
            levels_arr_check(max_depth, levels_ptr_arr);
            levels_ptr_arr[depth].push_back(nullptr);
            if (par_node && node_was_left) {
                par_node->left = new_false_node;
                node = new_false_node;
                levelBuildHelper(node, true, node ? node->left : nullptr, depth, depth + 1, max_depth, levels_ptr_arr);
            }
            if (par_node && !node_was_left) {
                par_node->right = new_false_node;
                node = new_false_node;
                levelBuildHelper(node, false, node ? node->right : nullptr, depth, depth + 1, max_depth, levels_ptr_arr);
            }
        }

        if (node && (node->val < 200)) {
            max_depth = depth > max_depth ? depth : max_depth;
            levels_arr_check(max_depth, levels_ptr_arr);
            levels_ptr_arr[depth].push_back(node);
        }
        levelBuildHelper(node, true, node ? node->left : nullptr, depth, depth + 1, max_depth, levels_ptr_arr);
        levelBuildHelper(node, false, node ? node->right : nullptr, depth, depth + 1, max_depth, levels_ptr_arr);
        return;
    }

    void levelBuildHelper2(TreeNode* node, int depth,
        int& max_depth, vector<vector<TreeNode*>>& levels_ptr_arr)
    {
        if (!node) {
            if (depth > max_depth) {
                return;
            }
            levels_arr_check(max_depth, levels_ptr_arr);
            levels_ptr_arr[depth].push_back(nullptr);
            levelBuildHelper2(nullptr, depth + 1, max_depth, levels_ptr_arr);
            levelBuildHelper2(nullptr, depth + 1, max_depth, levels_ptr_arr);
            return;
        }

        if (node) {
            max_depth = depth > max_depth ? depth : max_depth;
            levels_arr_check(max_depth, levels_ptr_arr);
            levels_ptr_arr[depth].push_back(node);
        }

        levelBuildHelper2(node ? node->left : nullptr, depth + 1, max_depth, levels_ptr_arr);
        levelBuildHelper2(node ? node->right : nullptr, depth + 1, max_depth, levels_ptr_arr);
        return;
    }

    void levelBuildHelper3(TreeNode* node, int depth,
        int& max_depth, vector<level_info>& levels_ptr_arr)
    {
        if (!node) {
            if (depth > max_depth) {
                return;
            }
            levels_arr_check_3(max_depth, levels_ptr_arr);
            if (levels_ptr_arr[depth].first_num) {
                levels_ptr_arr[depth].nulls_since_first++;
                if (levels_ptr_arr[depth].last_num) {
                    levels_ptr_arr[depth].nulls_since_last++;
                }
            }
            levelBuildHelper3(nullptr, depth + 1, max_depth, levels_ptr_arr);
            levelBuildHelper3(nullptr, depth + 1, max_depth, levels_ptr_arr);
            return;
        }

        if (node) {
            max_depth = depth > max_depth ? depth : max_depth;
            levels_arr_check_3(max_depth, levels_ptr_arr);
            if (levels_ptr_arr[depth].first_num) {
                if (levels_ptr_arr[depth].last_num) {
                    levels_ptr_arr[depth].nulls_since_last = 0;
                }
                levels_ptr_arr[depth].last_num = node;
                levels_ptr_arr[depth].nums_since_first++;
            } else {
                levels_ptr_arr[depth].first_num = node;
            }
        }

        levelBuildHelper3(node ? node->left : nullptr, depth + 1, max_depth, levels_ptr_arr);
        levelBuildHelper3(node ? node->right : nullptr, depth + 1, max_depth, levels_ptr_arr);
        return;
    }

    int widthOfBinaryTree(TreeNode* root)
    {
        int depth = 0;
        int max_depth = 0;
        vector<level_info> levels_ptr_arr;
        levelBuildHelper3(root, depth, max_depth, levels_ptr_arr);
        vector<int> width_arr;
        int max_width = 0;
        for (const auto& level_info_obj : levels_ptr_arr) {
            if (level_info_obj.first_num && !level_info_obj.last_num) {
                width_arr.push_back(1);
                max_width = 1 > max_width ? 1 : max_width;
                continue;
            }
            if (level_info_obj.first_num && level_info_obj.last_num) {
                int level_width = 1 + level_info_obj.nums_since_first
                    + level_info_obj.nulls_since_first - level_info_obj.nulls_since_last;
                max_width = level_width > max_width ? level_width : max_width;
                width_arr.push_back(level_width);
                continue;
            }
        }
        return max_width;
    }

    int widthOfBinaryTree1(TreeNode* root)
    {
        int depth = 0;
        int max_depth = 0;
        vector<vector<TreeNode*>> levels_ptr_arr;
        levelBuildHelper2(root, depth, max_depth, levels_ptr_arr);
        vector<int> width_arr;
        int max_width = 0;
        for (const auto& arr : levels_ptr_arr) {
            if (arr.size() == 1) {
                width_arr.push_back(1);
                max_width = 1 > max_width ? 1 : max_width;
                continue;
            }
            int first_node_idx = -1;
            int second_node_idx = -1;
            int i = 0;
            int len = static_cast<int>(arr.size());
            while (i < len) {
                if (arr[i] && (first_node_idx == -1)) {
                    first_node_idx = i;
                } else if (arr[i] && (first_node_idx != -1)) {
                    second_node_idx = i;
                }
                i++;
            }
            int level_width = second_node_idx - first_node_idx + 1;
            max_width = level_width > max_width ? level_width : max_width;
            width_arr.push_back(level_width);
        }

        // now we need the
        return max_width;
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

    // case 1
    TreeNode* root = new TreeNode(1);
    {
        root->left = new TreeNode(3);
        root->right = new TreeNode(2);

        root->left->left = new TreeNode(5);
        root->right->right = new TreeNode(9);

        root->left->left->left = new TreeNode(6);
        root->right->right->left = new TreeNode(7);
    }

    {
        vector<int> inOrderArr;
        Sol.inorderPrint(root, inOrderArr);
        for (size_t i = 0; i < inOrderArr.size(); i++) {
            cout << inOrderArr[i] << ", ";
        }
        cout << endl;
        vector<int> postOrderArr;
        Sol.postorderPrint(root, postOrderArr);
        for (size_t i = 0; i < postOrderArr.size(); i++) {
            cout << postOrderArr[i] << ", ";
        }
        cout << endl;
    }

    int res = Sol.widthOfBinaryTree(root);
    cout << res << endl;
    return 0;
}