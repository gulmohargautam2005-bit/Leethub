class Solution {
public:
    int path =0;
    void dfs(int node,vector<vector<pair<int,int>>>&res,vector<bool> &visited)
    {
         visited[node]=true;
         for(int i =0;i<res[node].size();i++)
         {
            int neigh = res[node][i].first;
            int dir = res[node][i].second;
            if(visited[neigh]==false)
            {
                if(dir ==1)
                    path = path+1;
                dfs(neigh,res,visited);
            }
         }
    }
    int minReorder(int n, vector<vector<int>>& connections) {
        vector<vector<pair<int,int>>> res(n);
        vector<bool> visited(n);
        for( int i =0;i<connections.size();i++)
        {
            int src= connections[i][0];
            int dest = connections[i][1];
            res[src].push_back({dest,1});
            res[dest].push_back({src,0});
        }
        dfs(0, res, visited);
        return path;

    }
};