/*
Select Next Hangman Letter
medium
Moveworks
Software Engineer
Quick Overview
This question evaluates algorithm design and string-processing skills, specifically pattern filtering, frequency analysis across candidate words, set operations for excluding guessed letters, deterministic tie-breaking, and complexity reasoning.

Given the current state of a Hangman game, choose the next letter to guess. The pattern string contains revealed lowercase letters and '_' for unknown positions. The guessed collection contains letters that have already been guessed, including both correct and incorrect guesses. The dictionary is a list of possible words.

Preprocess the inputs by converting letters to lowercase, converting guessed letters into a set, and treating any revealed pattern letters as already guessed. A dictionary word is a candidate if it has the same length as the pattern, matches every revealed position exactly, and has no already-guessed letter in any unknown position. This last rule excludes letters known to be absent and also prevents hidden extra copies of already-revealed letters.

After finding all candidate words, count the total occurrences of each not-yet-guessed letter across all candidates. Return the letter with the largest aggregate frequency. If multiple letters have the same maximum frequency, return the alphabetically smallest one. If there are no candidates or no useful unguessed letter appears, return the empty string.

Examples
Example 1
Input
('_pp_e', {'p', 'e'}, ['apple', 'apply', 'ample', 'spore', 'angle'])
Output
'a'
Notes
Only 'apple' matches the pattern. The remaining unguessed letters are 'a' and 'l', each with frequency 1, so the alphabetically smaller 'a' is chosen.
Example 2
Input
('_a__', {'a', 'e', 'r'}, ['ball', 'mass', 'taco', 'lava', 'warm', 'ally', 'beta'])
Output
'l'
Notes
The candidates are 'ball', 'mass', and 'taco'. Words with hidden 'a', 'e', or 'r' in unknown positions are excluded. Frequencies include l=2 and s=2, so 'l' wins by alphabetical tie-break.
Constraints
0 <= len(pattern) <= 30
0 <= len(dictionary) <= 50000
Each dictionary word has length at most 30
pattern contains only lowercase English letters and '_'
guessed contains only lowercase English letters
dictionary words contain only lowercase English letters
*/

#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
using namespace std;
class Solution {
public:
    string solution(string pattern, unordered_set<char> guessed, vector<string> dictionary) {
        // edge case
        if (pattern.empty() || dictionary.empty()) {
            return "";
        }

        const int n = pattern.size();
        
        for (const auto ch : pattern) {
            if (ch != '_') {
                guessed.insert(ch);
            }
        }

        std::unordered_map<char, int> freq; // key: char candicate, value: frequency

        for (const auto& word : dictionary) {
            if (word.size() != n) {
                continue;
            }

            bool valid = true;

            for (int i = 0; i < n; ++i) {
                auto patternCh = pattern[i];
                auto ch = word[i];

                if (patternCh != '_' && ch != patternCh) {
                    valid = false;
                    break;
                }

                if (patternCh == '_' && guessed.count(ch)) {
                    valid = false;
                    break;
                }
            }

            if (!valid) {
                continue;
            }

            for (int i = 0; i < n; ++i) {
                auto patternCh = pattern[i];
                auto ch = word[i];

                if (patternCh == '_') {
                    ++freq[ch];
                }
            }
        }

        char res = ' ';
        int maxCount = 0;

        for (const auto& [ch, count] : freq) {
            if (count > maxCount || (count == maxCount && ch < res)) {
                res = ch;
                maxCount = count;
            }
        }

        return maxCount == 0 ? "" : std::string(1, res);
    }
};

/*
1. skip all words that have different size
2. skip all words that their revealed letters are not matched
3. skip all words that their '_' position char match characters in guessed
*/