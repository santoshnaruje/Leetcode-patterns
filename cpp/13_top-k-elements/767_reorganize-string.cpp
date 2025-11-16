/**
 *
 * Problem:
 * Given a string, find if its letters can be rearranged in such a way that no two
 * same characters come next to each other.
 * https://leetcode.com/problems/reorganize-string/
 *
 * Example 1:
 * Input: "aappp"
 * Output: "papap"
 * Explanation: In "papap", none of the repeating characters come next to each other.
 *
 * Example 2:
 * Input: "programming"
 * Output: "rgmrgmpiano" or "gmringmrpoa" or "gmrpagimnor", etc.
 * Explanation: None of the repeating characters come next to each other.
 *
 *
 * Time: O(n log(n))
 * Space: O(n)
 *
 * @param string str
 * @return string
 */
#include <string>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

string reorganizeString1(string str) {
  /**
   * The main idea is to start arranging the most frequent characters first, and then
   * the least frequent characters, this way we can make sure no same characters are
   * next each other.
   */
  unordered_map<char, int> freqMap;
  // O(n)
  for (char c : str) {
    freqMap[c]++;
  }
  
  auto cmp = [&freqMap](char a, char b) {
    return freqMap[a] < freqMap[b]; // max heap by frequency
  };
  priority_queue<char, vector<char>, decltype(cmp)> maxHeap(cmp);
  // O(m log(m)) m: unique character count
  for (auto& entry : freqMap) {
    maxHeap.push(entry.first);
  }
  
  char preChar = '\0';
  string result;
  // O(n log(m)) - every character being pop once, push once
  while (!maxHeap.empty()) {
    char c = maxHeap.top();
    maxHeap.pop();
    result += c;
    freqMap[c]--;
    /**
     * This `preChar` is the key to maintain no same characters next each other.
     * The straightforward solution for this is to pop() two characters from the
     * heap (e.g. `{a: 3}` and `{b: 2}`), so we can do `abab`, with the remaining
     * "a" we need to pop another character to separate it. With this `preChar`
     * here it can be achieved easily, we pop() "a" and "b", when "b" is popped,
     * "a" was the `preChar`, we only push it back when it still has unused count.
     * Since we push back "a" after adding "b" to the result, it's guaranteed that
     * the next popped "a" will after "b" in the final result.
     *
     * If there's only 1 item left in the heap (e.g. {"d": 2}), after it's being
     * popped and mark as `preChar`, since there's no more items in the heap, the
     * loop will stop immediately. If our result array length is not the same as
     * the original string length, then it's not possible to make sure no same
     * characters next each other.
     *
     */
    if (preChar != '\0' && freqMap[preChar] > 0) {
      maxHeap.push(preChar);
    }
    preChar = c;
  }
  if (result.length() == str.length()) {
    return result;
  }
  return "";
}

// Test
int main() {
  cout << reorganizeString1("aappp") << endl; // 'papap'
  cout << reorganizeString1("programming") << endl; // 'rgmrgmoapin'
  cout << reorganizeString1("aapa") << endl; // ''
  
  return 0;
}

