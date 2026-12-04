class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree, int size) {

            queue<int> q;
            vector<int> order;

            for (int i = 0; i < size; i++)
                if (indegree[i] == 0)
                    q.push(i);

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : graph[u]) {
                    if (--indegree[v] == 0)
                        q.push(v);
                }
            }

            return order;
        };

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, m);

        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree, n);

        if (groupOrder.size() != m || itemOrder.size() != n)
            return {};

        // Store sorted items by group
        vector<vector<int>> items(m);

        for (int i : itemOrder)
            items[group[i]].push_back(i);

        vector<int> ans;

        for (int g : groupOrder)
            for (int item : items[g])
                ans.push_back(item);

        return ans;
    }
};