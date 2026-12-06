class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;
        for (auto& edge : pairs) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        int st = pairs[0][0];
        for (auto& it : adj) {
            int node = it.first;
            if (outdegree[node] - indegree[node] == 1) {
                st = node;
                break;
            }
        }
        stack<int> s;
        vector<int> eulerPath;
        s.push(st);
        while (!s.empty()) {
            int curr = s.top();
            if (!adj[curr].empty()) {
                int ngbr = adj[curr].back();
                adj[curr].pop_back();
                s.push(ngbr);
            } else {
                eulerPath.push_back(curr);
                s.pop();
            }
        }
        reverse(eulerPath.begin(), eulerPath.end());
        vector<vector<int>> res;
        for (int i = 0; i < n; i++) {
            res.push_back({eulerPath[i], eulerPath[i + 1]});
        }
        return res;
    }
};