
class Solution {
private:

    vector<int> parent;
    vector<int> sz;

    // Find the leader of a component
    int find(int x) {

        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merge two components
    void unite(int a, int b) {

        a = find(a);
        b = find(b);

        if (a == b)
            return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

public:

    string smallestStringWithSwaps(
        string s,
        vector<vector<int>>& pairs
    ) {

        int n = s.size();

        // Step 1: Initialize DSU
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 2: Connect allowed swap indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 3: Collect characters by component
        vector<vector<char>> groups(n);

        for (int i = 0; i < n; i++) {

            int root = find(i);

            groups[root].push_back(s[i]);
        }

        // Step 4: Sort characters inside each group
        for (int i = 0; i < n; i++) {
            sort(groups[i].begin(), groups[i].end());
        }

        // Track the next unused character in each group
        vector<int> pos(n, 0);

        string ans = s;

        // Step 5: Reconstruct the smallest string
        for (int i = 0; i < n; i++) {

            int root = find(i);

            ans[i] = groups[root][pos[root]];

            pos[root]++;
        }

        return ans;
    }
};
