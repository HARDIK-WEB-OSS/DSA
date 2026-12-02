class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) return;

        if (sz[x] < sz[y])
            swap(x, y);

        parent[y] = x;
        sz[x] += sz[y];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        for (auto &p : pairs)
            unite(p[0], p[1]);

        vector<vector<int>> groups(n);

        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(i);

        for (auto &g : groups) {
            string chars;

            for (int i : g)
                chars += s[i];

            sort(chars.begin(), chars.end());
            sort(g.begin(), g.end());

            for (int j = 0; j < g.size(); j++)
                s[g[j]] = chars[j];
        }

        return s;
    }
};