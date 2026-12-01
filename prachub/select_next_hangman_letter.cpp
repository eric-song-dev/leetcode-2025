/*
1. get rid of s.size() != n
2. 
*/

#include <string>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
using namespace std;
class Solution {
public:
    string solution(string pattern, unordered_set<char> guessed, vector<string> dictionary) {
        const int n = pattern.size();

        std::unordered_map<int, char> index2Char;

        for (int i = 0; i < n; ++i) {
            auto ch = pattern[i];

            if (ch == '_') {
                continue;
            }

            index2Char[i] = ch;

            guessed.insert(ch);
        }

        std::unordered_map<char, int> freq; // key: char, value: frequency

        dictionary.erase(std::remove_if(dictionary.begin(), dictionary.end(), [&](const auto& s) {
            if (s.size() != n) {
                return true;
            }

            for (const auto& [i, ch] : index2Char) {
                if (s[i] != ch) {
                    return true;
                }
            }

            for (int i = 0; i < s.size(); ++i) {
                if (!index2Char.count(i)) {
                    if (guessed.count(s[i])) {
                        return true;
                    }
                }
            }

            for (int i = 0; i < s.size(); ++i) {
                if (!index2Char.count(i)) {
                    ++freq[s[i]];
                }
            }

            return false;
        }), dictionary.end());

        char res = ' ';
        int maxCount = 0;

        for (const auto& [ch, count] : freq) {
            if (count > maxCount) {
                maxCount = count;
                res = ch;
            }

            if (count == maxCount) {
                if (ch < res) {
                    maxCount = count;
                    res = ch;
                }
            }
        }

        return maxCount == 0 ? "" : std::string(1, res);
    }
};