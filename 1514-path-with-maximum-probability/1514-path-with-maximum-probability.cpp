class Solution {
public:
    void bfs(  priority_queue<pair<double,int>,vector<pair<double,int>>,less<pair<double,int>>> &pq,vector<vector<pair<int,double>>> &res,vector<double> &distance)
    {
        while(!pq.empty())
        {
            pair<double,int>p = pq.top();
            int node = p.second;
            double d = p.first;
            pq.pop();
            if(d<distance[node])
                continue;
            for(int i =0;i< res[node].size();i++)
            {
                pair<int,double> curr = res[node][i];
                int neigh = curr.first;
                double weight = curr.second;
                if(distance[neigh]<(d*weight))
                {
                    distance[neigh]=d*weight;
                    pq.push({d*weight,neigh});
                }

            }
        }
        
    }
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int,double>>> res(n);
        priority_queue<pair<double,int>,vector<pair<double,int>>,less<pair<double,int>>> pq;
        vector<double> distance(n,0.0);
        for(int i =0;i<edges.size();i++)
        {
             int src = edges[i][0];
             int dest = edges[i][1];
             double weight = succProb[i];
             res[src].push_back({dest,weight});
             res[dest].push_back({src,weight});
        }
        pq.push({1,start_node});
        distance[start_node]=1;
        bfs(pq,res,distance);
        return distance[end_node];
    }
};