/**
 *
 * Problem:
 * Given a string, sort it based on the decreasing frequency of its characters.
 * https://leetcode.com/problems/sort-characters-by-frequency/
 *
 * Example 1:
 * Input: "Programming"
 * Output: "rrggmmPiano"
 * Explanation: 'r', 'g', and 'm' appeared twice, so they need to appear before any
 * other character.
 *
 * Example 2:
 * Input: "abcbab"
 * Output: "bbbaac"
 * Explanation: 'b' appeared three times, 'a' appeared twice, and 'c' appeared only once.
 *
 * Note: this problem is similar as 347_top-k-frequent-elements, we can treat this
 * problem as "top n frequent elements" and use the same strategy to solve it. However,
 * we will try to use a different solution here to demonstrate how "counting sort" is
 * used when solving problems related to "frequency".
 *
 * Time: O(n)
 * Space: O(n)
 *
 * @param string str
 * @return string
 */
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>

using namespace std;

string sortCharactersByFrequency(string str) {
  unordered_map<char, int> freqMap;
  // O(n)
  for (char c : str) {
    freqMap[c]++;
  }
  vector<vector<char>> buckets(str.length() + 1);
  // O(m): m is the unique character count
  for (auto& entry : freqMap) {
    buckets[entry.second].push_back(entry.first);
  }
  string result;
  /**
   * loop inside loop, but the total time complexity is O(n), cause each character
   * will only be pushed once.
   */
  for (int i = str.length(); i > 0; i--) {
    if (!buckets[i].empty()) {
      for (char c : buckets[i]) {
        result += string(i, c);
      }
    }
  }
  return result;
}

// Test
int main() {
  cout << sortCharactersByFrequency("Programming") << endl; // 'rrggmmPoain'
  cout << sortCharactersByFrequency("abcbab") << endl; // 'bbbaac'
  
  return 0;
}

