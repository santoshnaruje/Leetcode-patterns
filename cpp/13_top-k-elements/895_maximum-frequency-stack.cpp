/**
 *
 * Problem:
 * Design a class that simulates a Stack data structure, implementing the following two
 * operations:
 *  * push(int num): Pushes the number num on the stack.
 *  * pop(): Returns the most frequent number in the stack. If there is a tie, return the
 * number which was pushed later.
 * https://leetcode.com/problems/maximum-frequency-stack/
 *
 * Example 1:
 * Input: ["FreqStack","push","push","push","push","push","push","pop","pop","pop","pop"],
 *        [[],[5],[7],[5],[7],[4],[5],[],[],[],[]]
 * Output: [null,null,null,null,null,null,null,5,7,5,4]
 * Explanation: After making six .push operations, the stack is [5,7,5,7,4,5] from bottom
 * to top. Then:
 *
 * pop() -> returns 5, as 5 is the most frequent.
 * The stack becomes [5,7,5,7,4].
 *
 * pop() -> returns 7, as 5 and 7 is the most frequent, but 7 is closest to the top.
 * The stack becomes [5,7,5,4].
 *
 * pop() -> returns 5.
 * The stack becomes [5,7,4].
 *
 * pop() -> returns 4.
 * The stack becomes [5,7].
 *
 */
#include <unordered_map>
#include <vector>
#include <queue>
#include <iostream>

using namespace std;

class FrequencyStack2 {
public:
  /**
   * Not that intuitive but more efficient solution. Besides the frequency map (key is
   * number and value is the frequency), we also maintain another opposite map (key is
   * the frequency, and value is the number array), and then maintain a variable to
   * record the maximum frequency. This way, for every pop() we can get the number
   * array for maximum frequency directly, and since it's an array, it will maintain
   * the inserted order freely, so what we need is just to pop the last one.
   */
  FrequencyStack2() {
    /**
     * Space: O(n)
     */
    maxFreq = -1;
  }

  /**
   *
   * Time: O(1)
   *
   * @param int num
   * @return void
   */
  void push(int num) {
    numToFreqMap[num]++;
    int freq = numToFreqMap[num];
    if (freqToNumMap.find(freq) == freqToNumMap.end()) {
      freqToNumMap[freq] = vector<int>();
    }
    freqToNumMap[freq].push_back(num);
    maxFreq = max(maxFreq, freq);
  }

  /**
   *
   * Time: O(1)
   *
   * @return int
   */
  int pop() {
    int result = freqToNumMap[maxFreq].back();
    freqToNumMap[maxFreq].pop_back();
    numToFreqMap[result]--;
    // remember to decrease `maxFreq` if the corresponding array is empty after pop()
    if (freqToNumMap[maxFreq].empty()) {
      /**
       * Why `maxFreq--` works? How to make sure there is a number array for
       * `maxFreq - 1`? Imagine now the max frequency is 5. After popping the number
       * with frequency 5, the map entry for frequency 5 is empty. It is guaranteed
       * that there should be a number with frequency 4 (the one we just popped,
       * whose frequency will subtract 1 from 5). This is also the maximum possible
       * max frequency at this stage.
       */
      maxFreq--;
    }
    return result;
  }

private:
  int maxFreq;
  unordered_map<int, int> numToFreqMap;
  unordered_map<int, vector<int>> freqToNumMap;
};

// Test
int main() {
  FrequencyStack2 freqStack2;
  freqStack2.push(5);
  freqStack2.push(7);
  freqStack2.push(5);
  freqStack2.push(7);
  freqStack2.push(4);
  freqStack2.push(5);
  cout << freqStack2.pop() << endl; // 5
  cout << freqStack2.pop() << endl; // 7
  cout << freqStack2.pop() << endl; // 5
  cout << freqStack2.pop() << endl; // 4
  
  return 0;
}

