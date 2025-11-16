/**
 *
 * Problem:
 * Given a string and a pattern, find all anagrams of the pattern in the given string.
 * "Anagram" is actually a Permutation of a string. Write a function to return a list of
 * starting indices of the anagrams of the pattern in the given string.
 * https://leetcode.com/problems/find-all-anagrams-in-a-string/
 *
 * Example 1:
 * Input: String="ppqp", Pattern="pq"
 * Output: [1, 2]
 * Explanation: The two anagrams of the pattern in the given string are "pq" and "qp".
 *
 * Example 2:
 * Input: String="abbcabc", Pattern="abc"
 * Output: [2, 3, 4]
 * Explanation: The three anagrams of the pattern in the given string are "bca", "cab", and
 * "abc".
 *
 * Time: O(n + m)
 * Space: O(m)
 *
 * Note: exactly the same as 567_permutation-in-string.js, see detail explanations there, the
 * only difference is for this problem we need to record the `windowStart` when there's a
 * full match, and continue the loop to find all full matches.
 *
 * @param string string
 * @param string pattern
 * @return vector<int>
 */
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>

using namespace std;

vector<int> findAllAnagramsInString(string& string, string& pattern) {
  unordered_map<char, int> charCountMapInPattern;
  for (int i = 0; i < pattern.length(); i++) {
    charCountMapInPattern[pattern[i]]++;
  }
  int expectedMatchCount = charCountMapInPattern.size();

  int windowStart = 0;
  int windowEnd = 0;

  int matchedCharCount = 0;
  vector<int> resultIndices;

  unordered_map<char, int> charCountMapInWindow;
  while (windowEnd < string.length()) {
    char endChar = string[windowEnd];
    if (charCountMapInPattern.find(endChar) != charCountMapInPattern.end()) {
      charCountMapInWindow[endChar]++;
      if (charCountMapInWindow[endChar] == charCountMapInPattern[endChar]) {
        matchedCharCount++;
      }
    }
    windowEnd++;

    if (windowEnd >= pattern.length()) {
      if (matchedCharCount == expectedMatchCount) {
        resultIndices.push_back(windowStart);
      }
      char startChar = string[windowStart];
      if (charCountMapInPattern.find(startChar) != charCountMapInPattern.end()) {
        if (
          charCountMapInWindow[startChar] == charCountMapInPattern[startChar]
        ) {
          matchedCharCount--;
        }
        charCountMapInWindow[startChar]--;
      }
      windowStart++;
    }
  }

  return resultIndices;
}

// Test
int main() {
  string str1 = "ppqp";
  string pattern1 = "pq";
  vector<int> result1 = findAllAnagramsInString(str1, pattern1);
  for (int idx : result1) {
    cout << idx << " ";
  }
  cout << endl; // 1 2
  
  string str2 = "abbcabc";
  string pattern2 = "abc";
  vector<int> result2 = findAllAnagramsInString(str2, pattern2);
  for (int idx : result2) {
    cout << idx << " ";
  }
  cout << endl; // 2 3 4
  
  return 0;
}

