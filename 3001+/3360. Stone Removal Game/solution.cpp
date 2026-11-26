class Solution {
public:
    bool canAliceWin(int n) {
        int res = (21 - sqrt(441 - 8 \* n)) / 2;
        return res % 2 == 1;
    }
};
