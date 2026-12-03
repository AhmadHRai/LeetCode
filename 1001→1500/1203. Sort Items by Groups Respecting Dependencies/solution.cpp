class Solution {
    static bool topo(int N, const vector<int>& st, const vector<int>& adj,
    vector<int>& indeg, vector<int>& order) {
        order.resize(N);
        int qh = 0, qt = 0;
        for (int i = 0; i < N; i++)
        if (indeg[i] == 0)
        order[qt++] = i;
        while (qh < qt) {
            int u = order[qh++];
            for (int e = st[u]; e < st[u + 1]; e++) {
                int v = adj[e];
                if (--indeg[v] == 0)
                order[qt++] = v;
            }
        }
        return qt == N;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group,
    vector<vector<int>>& beforeItems) {
        int G = m;
        for (int i = 0; i < n; i++)
        if (group[i] == -1)
        group[i] = G++;

        // CSR for item graph and group graph
        vector<int> ist(n + 2, 0), gst(G + 2, 0);
        vector<int> iin(n, 0), gin(G, 0);
        int ie = 0, ge = 0;

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                ist[b + 1]++;
                iin[i]++;
                ie++;
                if (group[b] != group[i]) {
                    gst[group[b] + 1]++;
                    gin[group[i]]++;
                    ge++;
                }
            }
        }
        for (int i = 0; i < n; i++)
        ist[i + 1] += ist[i];
        for (int i = 0; i < G; i++)
        gst[i + 1] += gst[i];

        vector<int> iadj(ie), gadj(ge);
        vector<int> ipos(ist.begin(), ist.begin() + n);
        vector<int> gpos(gst.begin(), gst.begin() + G);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                iadj[ipos[b]++] = i;
                if (group[b] != group[i])
                gadj[gpos[group[b]]++] = group[i];
            }
        }

        vector<int> gorder, iorder;
        if (!topo(G, gst, gadj, gin, gorder))
        return {};
        if (!topo(n, ist, iadj, iin, iorder))
        return {};

        // counting sort: block per group in group topological order
        vector<int> cnt(G, 0), off(G, 0);
        for (int i = 0; i < n; i++)
        cnt[group[i]]++;
        int s = 0;
        for (int k = 0; k < G; k++) {
            int g = gorder[k];
            off[g] = s;
            s += cnt[g];
        }

        vector<int> res(n);
        for (int k = 0; k < n; k++) {
            int it = iorder[k];
            res[off[group[it]]++] = it;
        }
        return res;
    }

};
