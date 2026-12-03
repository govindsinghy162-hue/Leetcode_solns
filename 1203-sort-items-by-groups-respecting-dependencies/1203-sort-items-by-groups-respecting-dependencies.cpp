
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique group to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build graphs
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
        auto topo = [](vector<vector<int>>& graph,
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
                    if (--indegree[v] == 0)
                        q.push(v);
                }
            }

            if (result.size() != graph.size())
                return vector<int>();

            return result;
        };

        // Sort groups and items
        vector<int> sortedGroups = topo(groupGraph, groupIndegree);
        vector<int> sortedItems = topo(itemGraph, itemIndegree);

        if (sortedGroups.empty() || sortedItems.empty())
            return {};

        // Store items group-wise
        vector<vector<int>> itemsInGroup(m);

        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        // Final answer
        vector<int> ans;

        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
