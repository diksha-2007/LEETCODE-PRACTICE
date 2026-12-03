
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs for items and groups
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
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

        // Topological sort function
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree) {

            queue<int> q;
            vector<int> result;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0)
                    q.push(i);
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                result.push_back(u);

                for (int v : graph[u]) {
                    indegree[v]--;

                    if (indegree[v] == 0)
                        q.push(v);
                }
            }

            if (result.size() != graph.size())
                return vector<int>();

            return result;
        };

        // Sort items
        vector<int> sortedItems =
            topoSort(itemGraph, itemIndegree);

        // Sort groups
        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree);

        if (sortedItems.empty() || sortedGroups.empty())
            return {};

        // Store items according to their groups
        vector<vector<int>> groupedItems(m);

        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        // Build final answer using group order
        vector<int> ans;

        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
