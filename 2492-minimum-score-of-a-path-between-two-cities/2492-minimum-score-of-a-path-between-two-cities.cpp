class Solution {
public:
    int result =INT_MAX;
    void dfs(int node ,int tar, vector<vector<pair<int,int>>>& res,vector<bool> &visited,int &mini)
    {
        visited[node]=true;
        for(int i =0;i< res[node].size();i++)
        {
            pair<int,int> p = res[node][i];
            int neigh = p.first;
            int weigh = p.second;
            int old = mini;
            if(weigh<mini)
                mini = weigh;
            if(visited[neigh]==false)
            {
                dfs(neigh,tar,res,visited,mini);
            }
        }
    }
    int minScore(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int,int>>>res(n+1);
        vector<bool> visited(n+1,false);
        set<pair<int,int>> st;;
        int mini=INT_MAX;
        for(int i =0;i<roads.size();i++)
        {
            int src = roads[i][0];
            int dest = roads[i][1];
            int weigh = roads[i][2];
            res[src].push_back({dest,weigh});
            res[dest].push_back({src,weigh});
        }
        dfs(1,n,res,visited,mini);
        return mini;
    }
};