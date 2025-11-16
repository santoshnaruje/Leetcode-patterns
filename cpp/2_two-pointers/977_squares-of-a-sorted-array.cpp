/**
 *
 * Problem:
 * Given a sorted array, create a new array containing squares of  of the input array in
 * the sorted order.
 * https://leetcode.com/problems/squares-of-a-sorted-array/
 *
 * Example 1:
 * Input: [-2, -1, 0, 2, 3]
 * Output: [0, 1, 4, 4, 9]
 *
 * Example 2:
 * Input: [-3, -1, 0, 1, 2]
 * Output: [0 1 1 4 9]
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param vector<int> sortedArray
 * @return vector<int>
 */
#include <vector>
#include <cmath>
#include <iostream>

using namespace std;

vector<int> squaresOfSortedArray(vector<int>& sortedArray) {
  vector<int> squareSortedArray(sortedArray.size(), 0);

  int left = 0;
  int right = sortedArray.size() - 1;

  /**
   * Without this variable, we can use `.shift` to make sure the new value (larger)
   * will be inserted at the end of the array, but be aware that `.shift()` takes O(n)
   * so it's better to initialize the whole array first and use index to do insertion.
   */
  int nextIndex = squareSortedArray.size() - 1;

  // comparison starts from the start and the end of the array, large value first
  while (left <= right) {
    if (abs(sortedArray[left]) >= abs(sortedArray[right])) {
      squareSortedArray[nextIndex] = sortedArray[left] * sortedArray[left];
      left++;
    } else {
      squareSortedArray[nextIndex] = sortedArray[right] * sortedArray[right];
      right--;
    }
    nextIndex--;
  }

  return squareSortedArray;
}

// Test
int main() {
  vector<int> arr1 = {-2, -1, 0, 2, 3};
  vector<int> result1 = squaresOfSortedArray(arr1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // 0 1 4 4 9
  
  vector<int> arr2 = {-3, -1, 0, 1, 2};
  vector<int> result2 = squaresOfSortedArray(arr2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // 0 1 1 4 9
  
  return 0;
}

