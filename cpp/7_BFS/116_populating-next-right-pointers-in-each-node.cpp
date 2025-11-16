/**
 *
 * Problem:
 * Given a binary tree, connect each node with its level order successor. The last
 * node of each level should point to a null node.
 * https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/
 *
 *
 * Time: O(n)
 * Space: O(n)
 *
 * @param TreeNode* root
 * @return TreeNode*
 */
#include "_utils.h"
#include <queue>
#include <iostream>

using namespace std;

TreeNode* connectLevelNodeSibling(TreeNode* root) {
  if (!root) {
    return nullptr;
  }
  queue<TreeNode*> levelNodes;
  levelNodes.push(root);
  while (!levelNodes.empty()) {
    TreeNode* prevNode = nullptr;
    int levelLength = levelNodes.size();
    for (int i = 0; i < levelLength; i++) {
      TreeNode* node = levelNodes.front();
      levelNodes.pop();
      /**
       * The key logic is here: maintain a prevNode, for the beginning of each
       * level, set it to null, and update it when we traverse each node.
       */
      if (prevNode) {
        prevNode->next = node;
      }
      prevNode = node;
      if (node->left) {
        levelNodes.push(node->left);
      }
      if (node->right) {
        levelNodes.push(node->right);
      }
    }
  }
  return root;
}

/**
 * O(1) space solution which does not require storing all level nodes.
 */
TreeNode* connectLevelNodeSiblingWithConstantSpace(TreeNode* root) {
  TreeNode* levelStart = root;
  while (levelStart) {
    /**
     * A dummy node which represent the node before the first node of each level,
     * so its next is always pointed to the first node of each level.
     */
    TreeNode* dummyNodeBeforeNextLevelStart = new TreeNode(-1);
    /**
     * This variable acts as a pointer to move `dummyNodeBeforeNextLevelStart`
     * forward, who will connect the nodes on the next level. In each loop
     * below, it will always point to the last child node of the `current`, so
     * when `current` moves to next at the end of the loop, we can rely on this
     * variable as the role of "prev" in the next loop.
     */
    TreeNode* nextLevelNode = dummyNodeBeforeNextLevelStart;

    TreeNode* current = levelStart;
    while (current) {
      if (current->left) {
        nextLevelNode->next = current->left;
        nextLevelNode = nextLevelNode->next;
      }
      if (current->right) {
        nextLevelNode->next = current->right;
        nextLevelNode = nextLevelNode->next;
      }
      current = current->next;
    }
    levelStart = dummyNodeBeforeNextLevelStart->next;
    delete dummyNodeBeforeNextLevelStart;
  }
  return root;
}

/**
 * If the tree is a perfect binary tree (where each node must have 2 children expect
 * the leaf nodes), the above solution can be simplified further.
 * https://leetcode.com/problems/populating-next-right-pointers-in-each-node/
 *
 */
TreeNode* connectLevelNodeSiblingForPerfectBinaryTree(TreeNode* root) {
  TreeNode* levelStart = root;
  while (levelStart) {
    TreeNode* current = levelStart;
    while (current) {
      if (current->left) {
        // left node's next must be right node
        current->left->next = current->right;
      }
      if (current->right && current->next) {
        // right node's next must be next node's left
        current->right->next = current->next->left;
      }
      current = current->next;
    }
    // go to next level, because left node is always existed expect leaf node
    levelStart = levelStart->left;
  }
  return root;
}

// Test helper function
void printTreeLevelNodesWithNext(TreeNode* root) {
  TreeNode* levelStart = root;
  while (levelStart) {
    vector<int> levelValues;
    TreeNode* current = levelStart;
    levelStart = nullptr;
    while (current) {
      levelValues.push_back(current->val);
      if (!levelStart) {
        levelStart = current->left ? current->left : current->right;
      }
      current = current->next;
    }
    for (int val : levelValues) {
      cout << val << " ";
    }
    cout << endl;
  }
}

int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  TreeNode* result1 = connectLevelNodeSibling(tree1);
  printTreeLevelNodesWithNext(result1); // [1] [2, 3] [4, 5, 6, 7]
  
  return 0;
}

