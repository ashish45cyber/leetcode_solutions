class Solution {
public:
     vector<int> parent;
    vector<int> rank;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py) return;

        if (rank[px] < rank[py]) {
            parent[px] = py;
        }
        else if (rank[px] > rank[py]) {
            parent[py] = px;
        }
        else {
            parent[py] = px;
            rank[px]++;
        }
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for (auto &req : requests) {

            int u = req[0];
            int v = req[1];

            int pu = find(u);
            int pv = find(v);

            bool possible = true;

            // Check all restrictions
            for (auto &res : restrictions) {

                int x = res[0];
                int y = res[1];

                int px = find(x);
                int py = find(y);

                // Would merging u and v violate restriction?
                if ((pu == px && pv == py) ||
                    (pu == py && pv == px)) {

                    possible = false;
                    break;
                }
            }

            if (possible) {
                unite(u, v);
            }

            result.push_back(possible);
        }

        return result;
    }
};