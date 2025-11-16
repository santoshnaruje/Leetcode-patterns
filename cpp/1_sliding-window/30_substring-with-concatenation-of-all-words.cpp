/**
 *
 * Problem:
 * Given a string and a list of words, find all the starting indices of substrings in the
 * given string that are a concatenation of all the given words exactly once without any
 * overlapping of words. It is given that all words are of the same length.
 * https://leetcode.com/problems/substring-with-concatenation-of-all-words/
 *
 * Example 1:
 * Input: String="catfoxcat", Words=["cat", "fox"]
 * Output: [0, 3]
 * Explanation: The two substring containing both the words are "catfox" & "foxcat".
 *
 * Example 2:
 * Input: String="catcatfoxfox", Words=["cat", "fox"]
 * Output: [3]
 * Explanation: The only substring containing both the words is "catfox".
 *
 * Time: O(m * n * len)
 * Space: O(m + len) <- `substr` creates a new string which will cost `len`
 *
 * Not: the approach we used here is not related to sliding window technically, because
 * we didn't pick up the result of the current move in the next move, e.g. every loop we
 * create a new `visitedWordCountMap` (aggregation).
 *
 * @param string string
 * @param vector<string> words
 * @return vector<int>
 */
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>

using namespace std;

vector<int> substringWithConcatenationOfAllWords(string& string, vector<string>& words) {
  int wordLength = words[0].length();
  unordered_map<string, int> wordCountMap;
  // O(m)
  for (int i = 0; i < words.size(); i++) {
    wordCountMap[words[i]]++;
  }

  int lastIndex = string.length() - wordLength * words.size();
  vector<int> resultIndices;

  // O(n - m * len)
  for (int startIndex = 0; startIndex <= lastIndex; startIndex++) {
    unordered_map<string, int> visitedWordCountMap;
    // O(m)
    for (int i = 0; i < words.size(); i++) {
      // O(len)
      string word = string.substr(startIndex + i * wordLength, wordLength);
      // exit loop immediately if word is not existed
      if (wordCountMap.find(word) == wordCountMap.end()) {
        break;
      }
      visitedWordCountMap[word]++;
      // exit loop immediately if word count is larger than expected
      if (visitedWordCountMap[word] > wordCountMap[word]) {
        break;
      }

      /**
       * Every word can find a match and the for loop finished without breaking,
       * it's guaranteed that this is a valid start index.
       */
      if (i == words.size() - 1) {
        resultIndices.push_back(startIndex);
      }
    }
  }

  return resultIndices;
}

// Test
int main() {
  string str1 = "catfoxcat";
  vector<string> words1 = {"cat", "fox"};
  vector<int> result1 = substringWithConcatenationOfAllWords(str1, words1);
  for (int idx : result1) {
    cout << idx << " ";
  }
  cout << endl; // 0 3
  
  string str2 = "catcatfoxfox";
  vector<string> words2 = {"cat", "fox"};
  vector<int> result2 = substringWithConcatenationOfAllWords(str2, words2);
  for (int idx : result2) {
    cout << idx << " ";
  }
  cout << endl; // 3
  
  return 0;
}

