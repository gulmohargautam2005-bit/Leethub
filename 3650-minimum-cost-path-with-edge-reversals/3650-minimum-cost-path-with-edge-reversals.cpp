class Solution {
public:
    void bfs( priority_queue<vector<int>,vector<vector<int>>,greater<vector<int>>>&pq, vector<vector<vector<int>>> &res,vector<vector<int>> &distance)
    {
        while(!pq.empty())
        {
            vector<int> p = pq.top();
            pq.pop();
             int d = p[0];
            int node = p[1];
            bool flag = p[2];
            if(d>distance[node][flag])
                continue;
            for(int i =0;i<res[node].size();i++)
            {
                vector <int> curr = res[node][i];
                int neigh = curr[0];
                int weigh = curr[1];
                int dir   = curr[2];
                
                if((flag == false && dir ==0 )|| (flag ==true ))
                {
                    bool newflag = flag;
                    if(distance[neigh][newflag]>d+weigh )
                    {
                        distance[neigh][newflag]=d+weigh;
                        pq.push({distance[neigh][newflag],neigh,newflag}); 
                    }
                }
            }
        }
    }
    int minCost(int n, vector<vector<int>>& edges) {
        vector<vector<vector<int>>> res(n);
        priority_queue<vector<int>,vector<vector<int>>,greater<vector<int>>>pq;
        vector<vector<int>> distance(n,vector<int>(2,INT_MAX));
        bool flag = true;
        for(int i =0;i<edges.size();i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            int weigh = edges[i][2];
            res[src].push_back({dest,weigh,0});
            res[dest].push_back({src,2*weigh,1});
        }
        distance[0][1]=0;
        pq.push({0,0,1});
        bfs(pq,res,distance);
        return distance[n-1][1] == INT_MAX ? -1 : distance[n-1][1];
    }
};