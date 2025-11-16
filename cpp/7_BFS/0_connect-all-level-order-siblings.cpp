/**
 *
 * Problem:
 * Given a binary tree, connect each node with its level order successor. The last
 * node of each level should point to the first node of the next level.
 *
 *
 * Time: O(n)
 * Space: O(n)
 *
 * Note: similar as 116_populating-next-right-pointers-in-each-node, this problem is
 * even simpler: we don't need to know the start of each level, just follow the
 * traditional BFS traversal, and update next accordingly.
 *
 * @param TreeNode* root
 * @return TreeNode*
 */
#include "_utils.h"
#include <queue>
#include <iostream>

using namespace std;

TreeNode* connectAllLevelNodeSiblings(TreeNode* root) {
  if (!root) {
    return nullptr;
  }

  queue<TreeNode*> queue;
  queue.push(root);
  TreeNode* prev = nullptr;
  while (!queue.empty()) {
    TreeNode* node = queue.front();
    queue.pop();
    if (prev) {
      prev->next = node;
    }
    prev = node;
    if (node->left) {
      queue.push(node->left);
    }
    if (node->right) {
      queue.push(node->right);
    }
  }
  return root;
}

// Test helper function
void printNodesWithNext(TreeNode* root) {
  TreeNode* current = root;
  vector<int> values;
  while (current) {
    values.push_back(current->val);
    current = current->next;
  }
  for (int val : values) {
    cout << val << " ";
  }
  cout << endl;
}

int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  TreeNode* result1 = connectAllLevelNodeSiblings(tree1);
  printNodesWithNext(result1); // [1, 2, 3, 4, 5, 6, 7]
  
  vector<int> arr2 = {12, 7, 1, -1, 9, 10, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  TreeNode* result2 = connectAllLevelNodeSiblings(tree2);
  printNodesWithNext(result2); // [12, 7, 1, 9, 10, 5]
  
  return 0;
}

