#ifndef _UTILS_H
#define _UTILS_H

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// ListNode structure for linked list problems
struct ListNode {
  int val;
  ListNode* next;
  ListNode(int x) : val(x), next(nullptr) {}
};

// TreeNode structure for binary tree problems
struct TreeNode {
  int val;
  TreeNode* left;
  TreeNode* right;
  TreeNode* next;  // for problems requiring next pointer
  TreeNode(int x) : val(x), left(nullptr), right(nullptr), next(nullptr) {}
};

// Helper function to build a linked list from an array
ListNode* buildLinkedList(vector<int>& array) {
  if (array.empty()) return nullptr;
  ListNode* head = new ListNode(array[0]);
  ListNode* current = head;
  for (int i = 1; i < array.size(); i++) {
    current->next = new ListNode(array[i]);
    current = current->next;
  }
  return head;
}

// Helper function to print a linked list
void printLinkedList(ListNode* head) {
  vector<int> listArray;
  ListNode* current = head;
  while (current) {
    listArray.push_back(current->val);
    current = current->next;
  }
  for (int i = 0; i < listArray.size(); i++) {
    cout << listArray[i];
    if (i < listArray.size() - 1) {
      cout << " -> ";
    }
  }
  cout << endl;
}

// Helper function to build a binary tree from BFS array representation
TreeNode* buildTreeBFS(vector<int>& array) {
  if (array.empty() || array[0] == -1) return nullptr;
  TreeNode* root = new TreeNode(array[0]);
  queue<TreeNode*> parentQueue;
  parentQueue.push(root);
  int i = 1;
  while (i < array.size()) {
    TreeNode* parent = parentQueue.front();
    parentQueue.pop();
    if (i < array.size() && array[i] != -1) {
      parent->left = new TreeNode(array[i]);
      parentQueue.push(parent->left);
    }
    i++;
    if (i < array.size() && array[i] != -1) {
      parent->right = new TreeNode(array[i]);
      parentQueue.push(parent->right);
    }
    i++;
  }
  return root;
}

#endif

