class Solution {
public: 
    bool dfs(int node , int dest , vector<vector<int>> & res, vector<bool> &visited)
    {
        visited[node]=true;
        if(node == dest)
            return true;
        bool reachable  = false;
        for(int i =0;i< res[node].size();i++)
        {
            int neigh = res[node][i];
            if(visited[neigh]==false)
                {
                    if(dfs(neigh,dest,res,visited))
                    {
                        reachable = true;
                    }
                }
        }
        return reachable;
    } 
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        vector<vector<int>> res(numCourses);
        vector<bool>visited(numCourses,false);
        for(int  i= 0;i< prerequisites.size();i++)
        {
            int src = prerequisites[i][0];
            int dest= prerequisites[i][1];
            res[src].push_back(dest);
        }
        int Q = queries.size();
        vector<bool> result(Q);
        for(int i =0;i< Q;i++)
        {
            int src = queries[i][0];
            int dest = queries[i][1];
            fill(visited.begin(), visited.end(), false);
            result[i]=dfs(src,dest,res,visited);
        }
        return result;
    }
};