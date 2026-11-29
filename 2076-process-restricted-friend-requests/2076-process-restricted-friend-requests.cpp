
class Solution {
public:

    vector<int> parent;
    vector<int> sz;

    // Find the representative of a group
    int find(int x) {

        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merge two groups
    void unite(int a, int b) {

        a = find(a);
        b = find(b);

        if (a == b)
            return;

        // Union by size
        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {

        // Initially everyone belongs to their own group
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> ans;

        // Process each request
        for (auto &req : requests) {

            int u = req[0];
            int v = req[1];

            int ru = find(u);
            int rv = find(v);

            // Already in the same group
            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;

            // Check every restriction
            for (auto &r : restrictions) {

                int x = r[0];
                int y = r[1];

                int rx = find(x);
                int ry = find(y);

                // Would merging ru and rv
                // violate this restriction?
                if ((rx == ru && ry == rv) ||
                    (rx == rv && ry == ru)) {

                    allowed = false;
                    break;
                }
            }

            // Merge if no restriction is violated
            if (allowed) {
                unite(ru, rv);
                ans.push_back(true);
            }
            else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
