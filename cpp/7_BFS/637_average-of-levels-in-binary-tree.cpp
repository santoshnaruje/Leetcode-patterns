/**
 *
 * Problem:
 * Given a binary tree, populate an array to represent the averages of all of its
 * levels.
 * https://leetcode.com/problems/average-of-levels-in-binary-tree/
 *
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 5, 6, 7]
 * Output: [1, 2.5, 5.5]
 *
 * Example 2:
 * Input: [12, 7, 1, 9, 2, 10, 5]
 * Output: [12, 4, 6.5]
 *
 *
 * Time: O(n)
 * Space: O(n)
 *
 * @param TreeNode* root
 * @return vector<double>
 */
#include "_utils.h"
#include <queue>
#include <iostream>

using namespace std;

vector<double> averageOfLevel(TreeNode* root) {
  if (!root) {
    return {};
  }

  vector<double> result;
  queue<TreeNode*> levelNodes;
  levelNodes.push(root);
  while (!levelNodes.empty()) {
    int levelLength = levelNodes.size();
    double levelSum = 0;
    for (int i = 0; i < levelLength; i++) {
      TreeNode* node = levelNodes.front();
      levelNodes.pop();
      /**
       * Similar as 102_binary-tree-level-order-traversal, the only difference
       * is here we need to store the sum of each level nodes.
       */
      levelSum += node->val;
      if (node->left) {
        levelNodes.push(node->left);
      }
      if (node->right) {
        levelNodes.push(node->right);
      }
    }
    result.push_back(levelSum / levelLength);
  }
  return result;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  vector<double> result1 = averageOfLevel(tree1);
  for (double val : result1) {
    cout << val << " ";
  }
  cout << endl; // [1, 2.5, 5.5]
  
  vector<int> arr2 = {12, 7, 1, 9, 2, 10, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  vector<double> result2 = averageOfLevel(tree2);
  for (double val : result2) {
    cout << val << " ";
  }
  cout << endl; // [12, 4, 6.5]
  
  return 0;
}

