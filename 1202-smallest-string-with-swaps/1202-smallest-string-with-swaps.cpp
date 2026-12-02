
class Solution {
public:
    vector<int> parent, rank;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py) return;

        if (rank[px] < rank[py])
            parent[px] = py;
        else if (rank[px] > rank[py])
            parent[py] = px;
        else {
            parent[py] = px;
            rank[px]++;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;

        // Group indices by connected component
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Sort characters in each group
        for (auto &g : groups) {
            vector<int> indices = g.second;
            string chars = "";

            for (int idx : indices)
                chars += s[idx];

            sort(chars.begin(), chars.end());

            for (int j = 0; j < indices.size(); j++)
                s[indices[j]] = chars[j];
        }

        return s;
    }
};
