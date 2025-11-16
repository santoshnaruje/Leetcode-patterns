/**
 *
 * Problem:
 * Given a binary tree, populate an array to represent its level-by-level traversal.
 * You should populate the values of all nodes of each level from left to right in
 * separate sub-arrays.
 * https://leetcode.com/problems/binary-tree-level-order-traversal/
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 5, 6, 7]
 * Output: [[1], [2, 3], [4, 5, 6, 7]]
 *
 * Example 2:
 * Input: [12, 7, 1, null, 9, 10, 5]
 * Output: [[12], [7, 1], [9, 10, 5]]
 *
 * Time: O(n) <- need to traverse the whole tree, each node is visited exactly once
 * Space: O(n) <- the maximum node number of any level, i.e. n/2
 *
 * @param TreeNode* root
 * @return vector<vector<int>>
 */
#include "_utils.h"
#include <queue>
#include <iostream>

using namespace std;

vector<vector<int>> levelOrderTraverse(TreeNode* root) {
  if (!root) {
    return {};
  }

  vector<vector<int>> result;
  queue<TreeNode*> levelNodes;
  levelNodes.push(root);
  while (!levelNodes.empty()) {
    int levelLength = levelNodes.size();
    vector<int> values;
    for (int i = 0; i < levelLength; i++) {
      TreeNode* node = levelNodes.front();
      levelNodes.pop();
      values.push_back(node->val);
      if (node->left) {
        levelNodes.push(node->left);
      }
      if (node->right) {
        levelNodes.push(node->right);
      }
    }
    result.push_back(values);
  }
  return result;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  vector<vector<int>> result1 = levelOrderTraverse(tree1);
  for (auto& level : result1) {
    for (int val : level) {
      cout << val << " ";
    }
    cout << endl;
  } // [[1], [2, 3], [4, 5, 6, 7]]
  
  vector<int> arr2 = {12, 7, 1, -1, 9, 10, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  vector<vector<int>> result2 = levelOrderTraverse(tree2);
  for (auto& level : result2) {
    for (int val : level) {
      cout << val << " ";
    }
    cout << endl;
  } // [[12], [7, 1], [9, 10, 5]]
  
  return 0;
}

