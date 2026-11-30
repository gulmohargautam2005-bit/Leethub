class Solution {
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        vector<vector<int>> res(n);
        vector<int> indegree(n,0);
        vector<int> result;
        for(int i =0;i< edges.size();i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            res[src].push_back(dest);
            indegree[dest]++;
        }
        for(int i =0;i< indegree.size();i++)
        {
            if(indegree[i]==0)
                result.push_back(i);
        }
        return result;

    }
};