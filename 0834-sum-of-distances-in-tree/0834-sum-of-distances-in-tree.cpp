class Solution {
public:
    
    int dfs1(int node, int prevnode,vector<vector<int>>&res,int curr_depth,  vector<int> &count)
    {
        int total_depth = 1;

        for(int i =0;i< res[node].size();i++)
        {
            int neigh = res[node][i];
            if(neigh == prevnode)
            {
                continue;
            }
            total_depth += dfs1(neigh,node,res,curr_depth+1,count);
            
        }
        count[node]=total_depth;
        return total_depth;
    }
    void dfs2(int node,int prevnode, vector<int> &count,vector<vector<int>> &res,int N,vector<int> &result)
    {
        if(prevnode != -1)
            result[node] = result[prevnode] - count[node] + (N - count[node]);
     
        for(int i =0;i< res[node].size();i++)
        {
            int neigh = res[node][i];
            if(neigh == prevnode)
            {
                continue;
            }
            dfs2(neigh,node,count,res,N,result);
        }
    }
    vector<int> sumOfDistancesInTree(int n, vector<vector<int>>& edges) {
        vector<vector<int>> res(n);
        vector<int> count(n);
       vector<int> result(n);
       int curr_depth =0;
        for(int i =0;i<edges.size();i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            res[src].push_back(dest);
            res[dest].push_back(src);
        }
        dfs1(0,-1,res,curr_depth,count);
        for(int i = 1; i < n; i++) result[0] += count[i];
        dfs2(0,-1,count,res,n,result);
        return result;
        
    }
};