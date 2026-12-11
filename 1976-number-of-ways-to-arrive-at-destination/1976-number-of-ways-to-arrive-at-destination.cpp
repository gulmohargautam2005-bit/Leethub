class Solution {
public:
int count =0;
    void bfs(priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<pair<long long,int>>>pq,vector<vector<pair<int,long long>>> &res ,vector<long long> &distance,vector<long long > &countpath)
    {
        while(!pq.empty())
        {
            pair<long long,int> p = pq.top();
            pq.pop();
            int node = p.second;
            long long d = p.first;
            if(d>distance[node])
                continue;
            for(int i =0;i< res[node].size();i++)
            {
                pair<int,long long> curr = res[node][i];
                int neigh= curr.first;
                long long weight= curr.second;
                if(distance[neigh]>distance[node]+weight)
                {
                    pq.push({distance[node]+weight,neigh});
                    distance[neigh]=distance[node]+weight;
                    countpath[neigh]=countpath[node];
                }
                else if(distance[neigh]==distance[node]+weight)
                {
                     countpath[neigh]=(countpath[node]+countpath[neigh])%(1000000007);
                }
            }
        }
    }
   
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<vector<pair<int,long long>>> res(n+1);
        vector<bool> visited(n+1,false);
        vector<long long> distance(n+1, LLONG_MAX);
        vector<long long> countpath(n+1);
        priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<pair<long long,int>>>pq;
        int path =0;
        for(int  i =0;i< roads.size();i++)
        {
            int src = roads[i][0];
            int dest = roads[i][1];
            int weight = roads[i][2];
            res[src].push_back({dest,weight});
            res[dest].push_back({src,weight});
        }
        pq.push({0,0});
        distance[0]=0;
        countpath[0]=1;
        bfs(pq,res,distance,countpath);
        return countpath[n-1];
    }
};