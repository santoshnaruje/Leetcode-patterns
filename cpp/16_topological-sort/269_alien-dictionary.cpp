/**
 *
 * Problem:
 * There is a dictionary containing words from an alien language for which we don't know
 * the ordering of the alphabets. Write a method to find the correct order of the
 * alphabets in the alien language. It is given that the input is a valid dictionary and
 * there exists an ordering among its alphabets.
 * https://leetcode.com/problems/alien-dictionary/ (subscription)
 *
 * Example 1:
 * Input: Words: ["ba", "bc", "ac", "cab"]
 * Output: bac
 * Explanation: Given that the words are sorted lexicographically by the rules of the
 * alien language, so from the given words we can conclude the following ordering among
 * its characters:
 *  1. From "ba" and "bc", we can conclude that 'a' comes before 'c'.
 *  2. From "bc" and "ac", we can conclude that 'b' comes before 'a'
 * From the above two points, we can conclude that the correct character order is: "bac"
 *
 * Example 2:
 * Input: Words: ["ywx", "wz", "xww", "xz", "zyy", "zwz"]
 * Output: ywxz
 * Explanation: From the given words we can conclude the following ordering among its
 * characters:
 *  1. From "ywx" and "wz", we can conclude that 'y' comes before 'w'.
 *  2. From "wz" and "xww", we can conclude that 'w' comes before 'x'.
 *  3. From "xww" and "xz", we can conclude that 'w' comes before 'z'
 *  4. From "xz" and "zyy", we can conclude that 'x' comes before 'z'
 *  5. From "zyy" and "zwz", we can conclude that 'y' comes before 'w'
 * From the above five points, we can conclude that the correct character order is: "ywxz"
 *
 *
 * Time: O(EV)
 *  E: length of `words`, cause every pairs of words might derive a "edge".
 *  V: all appeared characters in the `words` array
 * Space: O(E + V)
 *
 * @param vector<string> words
 * @return string
 */
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <iostream>

using namespace std;

pair<vector<char>, bool> getOrderFromTwoWords(string& word1, string& word2) {
  int i = 0, j = 0;
  while (i < word1.length() && j < word2.length()) {
    if (word1[i] != word2[j]) {
      return {{word1[i], word2[j]}, true};
    }
    i++;
    j++;
  }
  /**
   * Invalid input data, e.g. ["abc", "ab"], "abc" should be "smaller" than "ab".
   */
  if (i < word1.length()) {
    return {{}, false};
  }
  /**
   * It can return null if no order can be derived from the above comparison,
   * e.g. "abc" and "abcd", we have no clue for any order.
   */
  return {{}, true};
}

string findAlienDictionaryOrder(vector<string>& words) {
  /**
   * Similar as problem 0_topological-sort, the only trick here is we need to compare
   * the words in the array to derive the "edge" in the graph. Also, the "vertex" of
   * the graph is no longer the number, so that's why we use map to store both `graph`
   * and `inDegrees`.
   */
  unordered_map<char, vector<char>> graph;
  unordered_map<char, int> inDegrees;
  /**
   * Initialize both of `graph` and `inDegrees` to make sure all appeared characters
   * have their own initializations, so that we can easily derive `sources` below like
   * the original problem.
   * Time: O(EV)
   */
  for (string word : words) {
    for (char c : word) {
      if (graph.find(c) == graph.end()) {
        graph[c] = vector<char>();
        inDegrees[c] = 0;
      }
    }
  }
  
  /**
   * `charOrderMap`: for unique "edge" purpose, for some cases the two different
   * word pair can derive the same order result, e.g. "ba" and "bc" -> "a" > "c",
   * "ac" and "cab" -> "a" > "c", we don't want to store the same "edge" twice,
   * so maintain this map to check.
   */
  unordered_set<string> charOrderMap;
  
  // O(E * m) E: the length of `words` array, m: the average length of each word, m <= V
  for (int i = 0; i < words.size() - 1; i++) {
    auto orderResult = getOrderFromTwoWords(words[i], words[i + 1]);
    if (!orderResult.second) {
      return "";
    }
    if (!orderResult.first.empty()) {
      string key = string(1, orderResult.first[0]) + string(1, orderResult.first[1]);
      if (charOrderMap.find(key) == charOrderMap.end()) {
        charOrderMap.insert(key);
        graph[orderResult.first[0]].push_back(orderResult.first[1]);
        inDegrees[orderResult.first[1]]++;
      }
    }
  }
  
  queue<char> sources;
  // O(V) V: all appeared characters in the `words`
  for (auto& entry : inDegrees) {
    if (entry.second == 0) {
      sources.push(entry.first);
    }
  }
  
  string result;
  // O(V + E)
  while (!sources.empty()) {
    char c = sources.front();
    sources.pop();
    result += c;
    for (char child : graph[c]) {
      inDegrees[child]--;
      if (inDegrees[child] == 0) {
        sources.push(child);
      }
    }
  }
  
  if (result.length() != inDegrees.size()) {
    return "";
  }
  
  return result;
}

// Test
int main() {
  vector<string> words1 = {"ba", "bc", "ac", "cab"};
  cout << findAlienDictionaryOrder(words1) << endl; // "bac"
  
  vector<string> words2 = {"ywx", "wz", "xww", "xz", "zyy", "zwz"};
  cout << findAlienDictionaryOrder(words2) << endl; // "ywxz"
  
  return 0;
}

