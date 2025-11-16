/**
 *
 * Problem:
 * Given the head of a Singly LinkedList, reverse the LinkedList. Write a function to
 * return the new head of the reversed LinkedList.
 * https://leetcode.com/problems/reverse-linked-list/
 *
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

ListNode* reverseLinkedList(ListNode* head) {
  ListNode* prev = nullptr;
  ListNode* current = head;
  while (current) {
    ListNode* next = current->next;
    current->next = prev;
    prev = current;
    current = next;
  }
  return prev;
}

/**
 * Do the reversion in the recursive manner.
 */
ListNode* reverseLinkedListRecursively(ListNode* head) {
  // set the stop condition first
  if (!head || !head->next) {
    return head;
  }
  // reverse from next to the end, return the end
  ListNode* end = reverseLinkedListRecursively(head->next);
  /**
   * Use example to illustrate: 1 -> 2 -> 3 -> 4 -> 5 -> null, at first head = 1,
   * after we do reverse from 2 to null, it will be 5 -> 4 -> 3 -> 2 -> null, but
   * 1 -> 2 is still there, so `head.next` is still 2, we need to reverse 1 -> 2
   * to 2 -> 1, so `head.next.next = head`, at the same time we need to do 1 -> null,
   * so `head.next = null`
   */
  head->next->next = head;
  head->next = nullptr;
  return end;
}

// Test
int main() {
  // loop
  vector<int> arr1 = {2, 4, 6, 8, 10};
  ListNode* head1 = buildLinkedList(arr1);
  ListNode* newHead1 = reverseLinkedList(head1);
  printLinkedList(newHead1); // 10 -> 8 -> 6 -> 4 -> 2

  // recursion
  vector<int> arr2 = {1, 3, 5, 7, 9};
  ListNode* head2 = buildLinkedList(arr2);
  ListNode* newHead2 = reverseLinkedListRecursively(head2);
  printLinkedList(newHead2); // 9 -> 7 -> 5 -> 3 -> 1
  
  return 0;
}

