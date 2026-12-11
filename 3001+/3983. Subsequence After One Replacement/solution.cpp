``cpp
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int i = 0;
        int j = 0;
        int n = s.size();
        for (char c : t) {
            j = max(j + (j < n && c == s[j]), i + 1);
            i += (i < n && c == s[i]);
        }
        return j >= n;
    }
};
``
