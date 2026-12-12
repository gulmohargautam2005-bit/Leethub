class Solution {
public:
    int maxi =INT_MIN;
    bool dfs(int node,int t,vector<vector<int>> &res , vector<bool>& visited, unordered_map<int,int> &boolMap)
    {
         visited[node]=true;
         boolMap[node]=t;
         if(node ==0)
         {
            return true;
         }
         for(int i=0;i< res[node].size();i++)
         {
            int neigh = res[node][i];
            if(visited[neigh]==false)
            {
                if(dfs(neigh,t+1,res,visited,boolMap))
                    return true;
            }
         }
        boolMap.erase(node);
        visited[node]=false;
        return false;
    }
    void dfsa(int node,int t, vector<vector<int>>& res, vector<bool> & visited, vector<int> &amount , unordered_map<int,int> &boolMap,int maxiprofit)
    {
        visited[node]=true;
        auto it = boolMap.find(node);
        if(it==boolMap.end()|| t<it->second)
            maxiprofit = maxiprofit+amount[node];
        else if(t == it->second)
            maxiprofit = maxiprofit + (amount[node]/2);
        if(res[node].size()==1 && node != 0)
        {
            if(maxiprofit > maxi)
                maxi = maxiprofit;
            return;
        }
        for(int i =0;i< res[node].size();i++)
        {
            int neigh = res[node][i];
            if(visited[neigh]==false)
                dfsa(neigh,t+1,res,visited,amount,boolMap,maxiprofit);
        }
    }
    int mostProfitablePath(vector<vector<int>>& edges, int bob, vector<int>& amount) {
        int n = amount.size();
        int maxiprofit=0;
        vector<vector<int>> res(n);
        unordered_map<int,int> boolMap;
        for(int i =0;i< edges.size();i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            res[src].push_back(dest);
            res[dest].push_back(src);
        }
        vector<bool> visited(n,false);
        dfs(bob,0,res,visited,boolMap);

        visited.assign(n,false);
        dfsa(0,0,res,visited,amount,boolMap,maxiprofit);
        return maxi;
    }
};