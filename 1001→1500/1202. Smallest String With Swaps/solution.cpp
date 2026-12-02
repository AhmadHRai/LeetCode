class Solution {
public:
    class DSU {
    private:
        vector<int> parent, sz;

    public:
        DSU(int n) {
            parent.resize(n);
            sz.assign(n, 1);

            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }

            return parent[x];
        }

        void unite(int a, int b) {
            a = find(a);
            b = find(b);

            if (a == b) return;

            if (sz[a] < sz[b]) {
                swap(a, b);
            }

            parent[b] = a;
            sz[a] += sz[b];
        }
    };

    string smallestStringWithSwaps(
    string s,
    vector<vector<int>>& pairs
    ) {
        int n = s.size();

        DSU dsu(n);

        // Connect all swappable indices.
        for (auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        // Store character frequencies per component.
        vector<array<int, 26>> groups(n);

        for (int i = 0; i < n; i++) {
            int root = dsu.find(i);

            groups[root][s[i] - 'a']++;
        }

        // Reconstruct the smallest possible string.
        for (int i = 0; i < n; i++) {
            int root = dsu.find(i);

            for (int j = 0; j < 26; j++) {
                if (groups[root][j] > 0) {
                    s[i] = 'a' + j;
                    groups[root][j]--;
                    break;
                }
            }
        }

        return s;
    }

};
