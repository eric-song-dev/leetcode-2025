/*
Underline Shortest Unique Substrings
Moveworks logo
Moveworks
● Medium
FULLTIME
PHONE SCREEN
Updated Nov 2026

Learn
Seen this before?
Question
Function
Examples
Constraints
Problem statement
Source note: Reported in a Moveworks phone screen for a full-time role. The report points to this algorithm exercise. We chose the function interface, the limits, fixed tie rules, and the examples.

Given an array of nonempty strings, transform every string by underlining its shortest substring that occurs in none of the other strings.

Compare substrings case-insensitively.
If several shortest substrings qualify, choose the one whose occurrence starts earliest in the current string.
Preserve each string's original casing and preserve the input order.
Wrap only the selected occurrence in the literal tags <u> and </u>.
If a string has no qualifying substring, return it unchanged.
Return the transformed strings.

Function
underlineShortestUniqueSubstrings(strings: String[]) → String[]
Examples
Example 1
strings = ["Bird","Cat","Cow","Dog","Wallaby"]
return = ["B<u>i</u>rd","Ca<u>t</u>","<u>Co</u>w","Do<u>g</u>","Wa<u>l</u>laby"]
For Bird, b also appears in Wallaby, while i appears in no other string, so the earliest shortest choice is i. For Cow, every single letter appears elsewhere, and Co is the earliest qualifying substring of length two. The other strings have the shown unique single-letter choices.

Example 2
strings = ["Rose","rose"]
return = ["Rose","rose"]
Comparison ignores case, so every substring of either string occurs in the other. Both strings remain unchanged.

Constraints
1 <= strings.length <= 200.
1 <= strings[i].length <= 200.
Every input string contains only uppercase or lowercase ASCII letters.
The inserted underline tags do not participate in comparisons.
*/

#include <algorithm>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>
#include <unordered_map>

/*
1. convert every string to lowercase
2. store every substring to a hashmap
*/

class Solution {
public:
    std::vector<std::string> underlineShortestUniqueSubstrings(std::vector<std::string>& strings) {
        // edge case
        if (strings.empty()) {
            return {};
        }

        const int n = strings.size();

        // 1. convert every string to lowercase
        auto lowerStrings = strings;
        for (auto& str : lowerStrings) {
            for (auto& ch : str) {
                ch = static_cast<char>(std::tolower(ch));
            }
        }

        std::unordered_map<std::string, int> owner; // key: substring, value: original string index

        for (int index = 0; index < n; ++index) {
            const auto& str = lowerStrings[index];

            for (int i = 0; i < str.size(); ++i) {
                for (int j = i + 1; j <= str.size(); ++j) {
                    auto substring = str.substr(i, j - i);

                    if (owner.count(substring) && owner[substring] != index) {
                        owner[substring] = -1;
                    } else {
                        owner[substring] = index;
                    }
                }
            }
        }

        std::vector<std::string> res = strings;

        for (int index = 0; index < n; ++index) {
            const auto& str = lowerStrings[index];
            
            bool found = false;

            for (int len = 1; len <= str.size(); ++len) {
                for (int i = 0; i + len <= str.size(); ++i) {
                    auto substring = str.substr(i, len);

                    if (owner[substring] == index) {
                        res[index].insert(i + len, "</u>");
                        res[index].insert(i, "<u>");

                        found = true;
                        break;
                    }
                }

                if (found) {
                    break;
                }
            }
        }



        return res;
    }
};