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

class KthLargest {
private:
    TreeNode* bst_root;
    int k_th;

public:
    void quickSortHelper(vector<int>& arr, int start, int end)
    {
        if (start >= end) {
            return;
        }
        int p = start;
        for (int i = start + 1; i <= end; i++) {
            if (arr[i] < arr[start]) {
                p++;
                swap(arr[p], arr[i]);
            }
        }
        swap(arr[start], arr[p]);
        quickSortHelper(arr, start, p - 1);
        quickSortHelper(arr, p + 1, end);
    }

    TreeNode* sortedArrayToBSTHelper(vector<int>& nums, int i, int j)
    {
        if (i > j) {
            return nullptr;
        }
        int mid = (i + j) / 2;
        TreeNode* new_node = new TreeNode(nums[mid]);
        new_node->left = sortedArrayToBSTHelper(nums, i, mid - 1);
        new_node->right = sortedArrayToBSTHelper(nums, mid + 1, j);
        return new_node;
    }

    void inorderLimitTraversalHelper(TreeNode* node, int& largest_kth_node_val, int& count)
    {
        if (node == nullptr || count >= k_th) {
            return;
        }
        inorderLimitTraversalHelper(node->right, largest_kth_node_val, count);
        // largest_kth_node_val = node->val > largest_kth_node_val
        //     ? node->val
        //     : largest_kth_node_val;
        largest_kth_node_val = count < k_th ? node->val : largest_kth_node_val;
        count++;
        inorderLimitTraversalHelper(node->left, largest_kth_node_val, count);
    }

    int add(int val)
    {
        TreeNode* new_node = new TreeNode(val);
        if (!bst_root) {
            bst_root = new_node;
        } else {

            TreeNode* travel_node = bst_root;
            while (travel_node) {
                if (val > travel_node->val) {
                    if (travel_node->right) {
                        travel_node = travel_node->right;
                    } else {
                        travel_node->right = new_node;
                        break;
                    }
                } else if (val < travel_node->val) {
                    if (travel_node->left) {
                        travel_node = travel_node->left;
                    } else {
                        travel_node->left = new_node;
                        break;
                    }
                } else {
                    if (!travel_node->right) {
                        travel_node->right = new_node;
                        break;
                    } else if (!travel_node->left) {
                        travel_node->left = new_node;
                        break;
                    } else {
                        // what if both children are taken - add between this
                        // and its left child - fuck balancing
                        new_node->left = travel_node->left;
                        travel_node->left = new_node;
                        break;
                    }
                }
            }
        }

        int largest_kth_node_val = bst_root->val;
        int count = 0;
        inorderLimitTraversalHelper(bst_root, largest_kth_node_val, count);
        return largest_kth_node_val;
    }

    KthLargest(int k, vector<int>& nums)
    {
        quickSortHelper(nums, 0, static_cast<int>(nums.size()) - 1);
        bst_root = sortedArrayToBSTHelper(nums, 0, static_cast<int>(nums.size()) - 1);
        k_th = k;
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
    // vector<int> nums = { 4, 5, 8, 2 };
    // KthLargest KthLargestObj(3, nums);
    // int res1 = KthLargestObj.add(3);
    // int res2 = KthLargestObj.add(5);
    // int res3 = KthLargestObj.add(10);
    // int res4 = KthLargestObj.add(9);
    // int res5 = KthLargestObj.add(4);
    // cout << res1 << endl;
    // cout << res2 << endl;
    // cout << res3 << endl;
    // cout << res4 << endl;
    // cout << res5 << endl;
    vector<int> nums = {};
    KthLargest KthLargestObj(1, nums);
    int res1 = KthLargestObj.add(-3);
    int res2 = KthLargestObj.add(-2);
    int res3 = KthLargestObj.add(-4);
    int res4 = KthLargestObj.add(0);
    int res5 = KthLargestObj.add(4);
    cout << res1 << endl;
    cout << res2 << endl;
    cout << res3 << endl;
    cout << res4 << endl;
    cout << res5 << endl;
    return 0;
}