/**
 *
 * Problem:
 * Given a sorted array of numbers, find if a given number key is present in the array.
 * Though we know that the array is sorted, we don't know if it's sorted in ascending or
 * descending order. You should assume that the array can have duplicates. Write a
 * function to return the index of the key if it is present in the array, otherwise
 * return -1.
 *
 * Example 1:
 * Input: [1, 2, 3, 3, 5, 6, 7], key = 5
 * Output: 4
 *
 * Example 2:
 * Input: [10, 6, 4], key = 10
 * Output: 0
 *
 *
 * Time: O(log n)
 * Space: O(1)
 *
 * @param vector<int> arr
 * @param int key
 * @return int
 */
#include <vector>
#include <iostream>

using namespace std;

int binarySearchWithUnknownOrder(vector<int>& arr, int key) {
  bool isAscending = arr[0] < arr[arr.size() - 1];
  int start = 0;
  int end = arr.size();
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (isAscending) {
      if (arr[middle] >= key) {
        end = middle;
      } else {
        start = middle + 1;
      }
    } else {
      if (arr[middle] <= key) {
        end = middle;
      } else {
        start = middle + 1;
      }
    }
  }
  return (start < arr.size() && arr[start] == key) ? start : -1;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 3, 5, 6, 7};
  cout << binarySearchWithUnknownOrder(arr1, 5) << endl; // 4
  
  vector<int> arr2 = {10, 6, 4};
  cout << binarySearchWithUnknownOrder(arr2, 10) << endl; // 0
  
  vector<int> arr3 = {10, 8, 4};
  cout << binarySearchWithUnknownOrder(arr3, 3) << endl; // -1
  
  return 0;
}

