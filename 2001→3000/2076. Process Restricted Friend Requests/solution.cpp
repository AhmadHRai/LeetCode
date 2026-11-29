class Solution {
    static constexpr int MAXN = 1000;
    using Bits = bitset<MAXN>;

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<Bits> F(n), E(n);

        // F = I_n (everyone starts in their own singleton equivalence class)
        for (int i = 0; i < n; ++i) {
            F[i].set(i);
        }

        // E = R_0 (direct restrictions)
        for (const auto& r : restrictions) {
            E[r[0]].set(r[1]);
            E[r[1]].set(r[0]);
        }

        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int u = req[0], v = req[1];

            // O(1) validity check via eagerly closed enmity matrix
            if (E[u].test(v)) {
                result.push_back(false);
                continue;
            }

            result.push_back(true);

            // O(1) check if already in the same equivalence class
            if (F[u].test(v)) {
                continue;
            }

            // Snapshot rows before applying the rank-2 outer-product update
            const Bits U = F[u], V = F[v];
            const Bits Eu = E[u], Ev = E[v];

            const Bits W = U | V;
            const Bits Ew = Eu | Ev;
            const Bits onlyHatedU = Eu & ~Ev;
            const Bits onlyHatedV = Ev & ~Eu;

            for (int i = 0; i < n; ++i) {
                if (W.test(i)) {
                    F[i] = W;
                    E[i] = Ew;
                } else if (onlyHatedU.test(i)) {
                    E[i] |= V;
                } else if (onlyHatedV.test(i)) {
                    E[i] |= U;
                }
            }
        }

        return result;
    }

};
