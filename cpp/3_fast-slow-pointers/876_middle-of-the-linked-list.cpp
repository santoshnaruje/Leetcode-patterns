/**
 *
 * Problem:
 * Given the head of a Singly LinkedList, write a method to return the middle node of
 * the LinkedList. If the total number of nodes in the LinkedList is even, return the
 * second middle node.
 * https://leetcode.com/problems/middle-of-the-linked-list/
 *
 * Example 1:
 * Input: 1 -> 2 -> 3 -> 4 -> 5 -> null
 * Output: 3
 *
 * Example 2:
 * Input: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> null
 * Output: 4
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param ListNode* head
 * @return ListNode*
 */
#include "_utils.h"
#include <iostream>

using namespace std;

ListNode* findMiddleOfLinkedList(ListNode* head) {
  ListNode* slowPointer = head;
  ListNode* fastPointer = head;
  /**
   * When fast pointer (2-step) reach the end, the slow pointer's position is at
   * the middle of the linked list.
   */
  while (fastPointer && fastPointer->next) {
    slowPointer = slowPointer->next;
    fastPointer = fastPointer->next->next;
  }
  return slowPointer;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5};
  ListNode* head1 = buildLinkedList(arr1);
  cout << findMiddleOfLinkedList(head1)->val << endl; // 3

  vector<int> arr2 = {1, 2, 3, 4, 5, 6};
  ListNode* head2 = buildLinkedList(arr2);
  cout << findMiddleOfLinkedList(head2)->val << endl; // 4

  vector<int> arr3 = {1, 2, 3, 4, 5, 6, 7};
  ListNode* head3 = buildLinkedList(arr3);
  cout << findMiddleOfLinkedList(head3)->val << endl; // 4
  
  return 0;
}

