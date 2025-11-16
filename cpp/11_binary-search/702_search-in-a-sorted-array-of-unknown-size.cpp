/**
 *
 * Problem:
 * Given an infinite sorted array (or an array with unknown size), find if a given
 * number "key" is present in the array. Write a function to return the index of the
 * "key" if it is present in the array, otherwise return -1. Since it is not possible to
 * define an array with infinite (unknown) size, you will be provided with an interface
 * `ArrayReader` to read elements of the array. `ArrayReader.get(index)` will return the
 * number at index; if the array's size is smaller than the index, it will return
 * `Integer.MAX_VALUE`.
 * https://leetcode.com/problems/search-in-a-sorted-array-of-unknown-size/ (subscription)
 *
 * Example 1:
 * Input: [4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30], key = 16
 * Output: 6
 * Explanation: The key is present at index '6' in the array.
 *
 * Example 2:
 * Input: [4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30], key = 11
 * Output: -1
 * Explanation: The key is not present in the array.
 *
 *
 * Time: O(log n)
 * Space: O(1)
 *
 * @param ArrayReader reader
 * @param int key
 * @return int
 */
#include <vector>
#include <climits>
#include <iostream>

using namespace std;

class ArrayReader {
public:
  vector<int> arr;
  ArrayReader(vector<int>& arr) : arr(arr) {}
  
  int get(int index) {
    if (index >= arr.size()) return INT_MAX;
    return arr[index];
  }
};

int searchInUnknownSizeArray(ArrayReader& reader, int key) {
  int start = 0;
  int end = 1;
  /**
   * The trick part here is we need to find the search range first, starting form [0, 1),
   * until we can find a `end` which is larger than the `key`.
   */
  while (reader.get(end) <= key) {
    // if we luckily find the `key`, return the index directly
    if (reader.get(end) == key) {
      return end;
    }
    int newStart = end + 1;
    /**
     * Every time we double the search range here to accelerate, `end + 1` is the new
     * start and the new end will be the `originalRange * 2`. This is to make sure the
     * searching range loop here can be finished in O(log n).
     */
    end += (end - start + 1) * 2;
    start = newStart;
  }

  // traditional binary search
  while (start < end) {
    int middle = start + (end - start) / 2;
    if (reader.get(middle) >= key) {
      end = middle;
    } else {
      start = middle + 1;
    }
  }
  return reader.get(start) == key ? start : -1;
}

// Test
int main() {
  vector<int> arr1 = {4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30};
  ArrayReader reader1(arr1);
  cout << searchInUnknownSizeArray(reader1, 16) << endl; // 6
  cout << searchInUnknownSizeArray(reader1, 11) << endl; // -1
  
  vector<int> arr2 = {1, 3, 8, 10, 15};
  ArrayReader reader2(arr2);
  cout << searchInUnknownSizeArray(reader2, 15) << endl; // 4
  cout << searchInUnknownSizeArray(reader2, 200) << endl; // -1
  
  return 0;
}

