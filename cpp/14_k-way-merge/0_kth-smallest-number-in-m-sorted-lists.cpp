/**
 *
 * Problem:
 * Given M sorted arrays, find the Kth smallest number among all the arrays.
 *
 * Example 1:
 * Input: L1=[2, 6, 8], L2=[3, 6, 7], L3=[1, 3, 4], K=5
 * Output: 4
 * Explanation: The 5th smallest number among all the arrays is 4, this can be verified
 * from the merged list of all the arrays: [1, 2, 3, 3, 4, 6, 6, 7, 8]
 *
 * Example 2:
 * Input: L1=[5, 8, 9], L2=[1, 7], K=3
 * Output: 7
 * Explanation: The 3rd smallest number among all the arrays is 7.
 *
 *
 * Time: O((k + m) log(m))
 * Space: O(m) <- for heap
 *
 * @param vector<vector<int>> lists
 * @param int k
 * @return int
 */
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

struct Item {
  int value;
  int listIndex;
  int itemIndex;
  Item(int v, int li, int ii) : value(v), listIndex(li), itemIndex(ii) {}
};

struct ItemComparator {
  bool operator()(const Item& a, const Item& b) {
    return a.value > b.value; // min heap
  }
};

int kthSmallestNumberInMSortedLists(vector<vector<int>>& lists, int k) {
  /**
   * Similar as the problem 23_merge-k-sorted-lists, the difference here is:
   *  * the input array is a nested number array, not array of linked lists, so we need to
   * store both the `listIndex` and `itemIndex` because we don't have `.next` to find the
   * next element of the current popped one
   *  * we only need to pop() k elements because the problem is asking kth smallest number
   */
  priority_queue<Item, vector<Item>, ItemComparator> minHeap;
  // O(m log(m))
  for (int i = 0; i < lists.size(); i++) {
    if (!lists[i].empty()) {
      minHeap.push(Item(lists[i][0], i, 0));
    }
  }
  int count = 0;
  // O(k log(m)) pop()/push() will only happen for k times at most
  while (!minHeap.empty()) {
    Item item = minHeap.top();
    minHeap.pop();
    count++;
    if (count == k) {
      return item.value;
    }
    int nextItemIndex = item.itemIndex + 1;
    if (nextItemIndex < lists[item.listIndex].size()) {
      minHeap.push(Item(lists[item.listIndex][nextItemIndex], item.listIndex, nextItemIndex));
    }
  }
  return -1;
}

// Test
int main() {
  vector<vector<int>> lists1 = {{2, 6, 8}, {3, 6, 7}, {1, 3, 4}};
  cout << kthSmallestNumberInMSortedLists(lists1, 5) << endl; // 4
  
  vector<vector<int>> lists2 = {{5, 8, 9}, {1, 7}};
  cout << kthSmallestNumberInMSortedLists(lists2, 3) << endl; // 7
  
  return 0;
}

