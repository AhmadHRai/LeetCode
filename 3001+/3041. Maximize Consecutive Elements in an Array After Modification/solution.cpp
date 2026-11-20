class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        static uint8_t cnt[1000002] = {0};

        int mn = 1000001, mx = 0;
        for (int v : nums) {
            if (cnt[v] < 2) ++cnt[v];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
        }

        int prev = 0, curr = 0, ans = 0;
        for (int x = mn; x <= mx; ++x) {
            uint8_t c = cnt[x];
            cnt[x] = 0; // Reset on the fly for subsequent test cases

            if (c == 0) {
                prev = curr;
                curr = 0;
            } else if (c == 1) {
                int next = curr + 1;
                prev = prev + 1;
                curr = next;
                ans = max({ans, prev, curr});
            } else { // c == 2
                prev = prev + 1;
                curr = prev + 1;
                if (curr > ans) ans = curr;
            }
        }

        return ans;
    }

};
