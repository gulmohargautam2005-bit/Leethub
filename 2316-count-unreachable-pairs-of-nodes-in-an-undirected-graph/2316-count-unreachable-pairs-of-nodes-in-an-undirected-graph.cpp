class Solution {
public:
    void dfs(int node ,vector<vector<int>>&res,vector<bool> &visited,vector<int> & temp)
    {
        visited[node]=true;
        temp.push_back(node);
        for(int i =0;i< res[node].size();i++)
        {
            int neigh = res[node][i];
            if(visited[neigh]==false)
                dfs(neigh,res,visited,temp);
        }
    }
    long long countPairs(int n, vector<vector<int>>& edges) {
        vector<vector<int>> res(n);
        vector<bool> visited(n,false);
        vector<int> temp;
        vector<vector<int>> component;
        for(int i =0;i< edges.size();i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            res[src].push_back(dest);
            res[dest].push_back(src);
        }
        for(int i =0;i< n;i++)
        {
            if(visited[i]==false)
            {
                dfs(i,res,visited,temp);
                component.push_back(temp);
                temp.clear();
            }
        }
        long long size = 0;
        long long remaining =n;

        for(int i =0;i< component.size();i++)
        {
            long long a = component[i].size();
            remaining = remaining -a;
            size = size +(a*remaining);
        }
        return size;

        
    }
};