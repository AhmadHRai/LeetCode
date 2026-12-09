``cpp

#include <bits/stdc++.h>
using namespace std;

class Solution {
    static constexpr int MAX_M = 5000;

    static int id(char c) {
        if ('0' <= c && c <= '9') {
            return c - '0';
        }

        if ('A' <= c && c <= 'Z') {
            return c - 'A' + 10;
        }

        return c - 'a' + 36;
    }

public:
    bool matchReplacement(string s, string sub,
    vector<vector<char>>& mappings) {

        int m = sub.size();

        // allowed[c] contains the pattern positions
        // that can match character c.
        array<bitset<MAX_M>, 62> allowed{};

        // Store the positions of each character in sub.
        array<vector<int>, 62> positions;

        for (int j = 0; j < m; j++) {
            int c = id(sub[j]);

            // A character can always match itself.
            allowed[c].set(j);

            positions[c].push_back(j);
        }

        // Add the allowed replacement characters.
        for (const auto& p : mappings) {
            int oldChar = id(p[0]);
            int newChar = id(p[1]);

            for (int j : positions[oldChar]) {
                allowed[newChar].set(j);
            }
        }

        // Tracks all currently active partial matches.
        bitset<MAX_M> state;

        for (char c : s) {
            // Extend existing partial matches.
            state <<= 1;

            // Start a new potential match.
            state.set(0);

            // Eliminate positions that cannot match c.
            state &= allowed[id(c)];

            // A complete match has been found.
            if (state.test(m - 1)) {
                return true;
            }
        }

        return false;
    }
};

``
