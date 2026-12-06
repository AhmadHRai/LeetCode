class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int n = static_cast<int>(pairs.size());

        // Power-of-2 capacity keeping load factor < 0.5 (an Eulerian path has <= n + 1 vertices)
        int cap = 4;
        while (cap < 2 * n + 2) cap <<= 1;
        const uint32_t mask = static_cast<uint32_t>(cap - 1);

        // Open-addressing hash table; -1 is a free sentinel since 0 <= start_i, end_i <= 10^9
        struct Slot {
            int key = -1;
            int head = -1;
            int deg = 0;
        };
        vector<Slot> table(cap);

        auto getSlot = [&](int x) -> int {
            uint32_t h = static_cast<uint32_t>(x);
            h ^= h >> 16;
            h *= 0x45d9f3bu;
            h ^= h >> 16;
            uint32_t idx = h & mask;
            while (table[idx].key != -1 && table[idx].key != x) {
                idx = (idx + 1) & mask;
            }
            if (table[idx].key == -1) {
                table[idx].key = x;
            }
            return static_cast<int>(idx);
        };

        // Forward-star (compressed flat adjacency list): 2 contiguous arrays, zero per-node vectors
        vector<int> to(n);
        vector<int> nxt(n);

        int firstSlot = -1;
        for (int i = 0; i < n; ++i) {
            int u = getSlot(pairs[i][0]);
            int v = getSlot(pairs[i][1]);
            if (i == 0) firstSlot = u;

            to[i] = v;
            nxt[i] = table[u].head;
            table[u].head = i;
            ++table[u].deg;
            --table[v].deg;
        }

        // Start at the unique vertex with outDegree - inDegree == 1, or any vertex for a circuit
        int startSlot = firstSlot;
        for (int i = 0; i < cap; ++i) {
            if (table[i].deg == 1) {
                startSlot = i;
                break;
            }
        }

        // Iterative Hierholzer's writing edges directly into `pairs` from back to front
        vector<int> stk;
        stk.reserve(n + 1);
        stk.push_back(startSlot);

        int writeIdx = n - 1;
        int prevKey = -1;

        while (!stk.empty()) {
            int u = stk.back();
            while (table[u].head != -1) {
                int e = table[u].head;
                table[u].head = nxt[e];
                u = to[e];
                stk.push_back(u);
            }
            stk.pop_back();

            int key = table[u].key;
            if (prevKey != -1) {
                pairs[writeIdx][0] = key;
                pairs[writeIdx][1] = prevKey;
                --writeIdx;
            }
            prevKey = key;
        }

        return std::move(pairs);
    }

};
