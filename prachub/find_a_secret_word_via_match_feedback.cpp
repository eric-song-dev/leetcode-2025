/*
Find a Secret Word via Match Feedback (Mastermind)
medium
Moveworks
Software Engineer
Quick Overview
This question evaluates algorithmic search, pattern-matching, and information-elimination skills in an interactive Mastermind-style word-guessing scenario, testing string comparison and combinatorial reasoning under constrained feedback.

You are given a list of unique candidate words wordlist. Every word has the same length L and contains only lowercase letters. One of them is the hidden secret word.

You can probe the secret with a guess: match(guess) returns an integer k equal to the number of positions i where guess[i] == secret[i] (exact-position matches). Using this feedback you must identify the secret using a small number of guesses (at most G, e.g. G = 10).

To make the strategy testable here, the oracle is simulated for you: implement findSecret(wordlist, secret) which internally calls match(guess) -> k against the given secret, runs your guessing strategy, and returns the secret word it identifies.

Approach. Maintain the set of words still consistent with all feedback received. Repeatedly pick a guess that minimizes the worst-case number of remaining candidates (minimax over the feedback buckets), call match, and discard every candidate whose feedback against the guess differs from the observed value. When match returns L, you've found the secret. This keeps the guess count well within typical limits (≈ O(log n) probes for random wordlists).

Return value: the identified secret word.

Examples
Example 1
Input
(['abc', 'abd', 'aac', 'xyz'], 'abd')
Output
'abd'
Notes
Words differ at one or two positions; elimination narrows to 'abd' within the guess budget.
Example 2
Input
(['a'], 'a')
Output
'a'
Notes
Singleton wordlist: the only candidate is the secret.
Constraints
1 <= |wordlist| <= 1000
1 <= L <= 10 (all words share the same length)
Words contain only lowercase letters and are unique
The secret is guaranteed to be present in wordlist
Maximum allowed guesses G (e.g. G = 10)
*/

#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;
class Solution {
private:
    int match(const std::string& a, const std::string& b) {
        if (a.size() != b.size()) {
            return 0;
        }

        int count = 0;

        for (int i = 0; i < a.size(); ++i) {
            if (a[i] == b[i]) {
                ++count;
            }
        }

        return count;
    }

    std::string getBestPivot(const std::vector<std::string>& candidates) {
        std::string bestPivot;
        int minMatches = INT_MAX;

        for (const auto& pivot : candidates) {
            std::vector<int> buckets(pivot.size() + 1, 0);

            for (const auto& word : candidates) {
                int matches = match(pivot, word);
                ++buckets[matches];
            }

            int maxMatches = *max_element(buckets.begin(), buckets.end());

            if (maxMatches < minMatches) {
                bestPivot = pivot;
                minMatches = maxMatches;
            }
        }

        return bestPivot;
    }

public:
    string findSecret(vector<string> wordlist, string secret) {
        // edge case
        if (wordlist.empty()) {
            return "";
        }
        
        while (!wordlist.empty()) {
            auto pivot = getBestPivot(wordlist);

            int matches = match(pivot, secret);
            if (matches == secret.size()) {
                return pivot;
            }

            std::vector<std::string> newCandidates;

            for (const auto& word : wordlist) {
                if (match(pivot, word) == matches) {
                    newCandidates.push_back(word);
                }
            }

            wordlist = std::move(newCandidates);
        }

        return "";
    }
};
