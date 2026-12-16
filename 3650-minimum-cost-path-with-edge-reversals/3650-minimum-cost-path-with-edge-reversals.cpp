class Solution {
public:
     void bfs(
        priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>>& pq,
        vector<vector<vector<int>>>& res,
        vector<int>& distance)
    {
        while(!pq.empty())
        {
            pair<int,int> p = pq.top();
            pq.pop();

            int d = p.first;
            int node = p.second;

            if(d > distance[node])
                continue;

            for(int i = 0; i < res[node].size(); i++)
            {
                vector<int> curr = res[node][i];

                int neigh = curr[0];
                int weigh = curr[1];

                if(distance[neigh] > d + weigh)
                {
                    distance[neigh] = d + weigh;

                    pq.push({distance[neigh], neigh});
                }
            }
        }
    }

    int minCost(int n, vector<vector<int>>& edges)
    {
        vector<vector<vector<int>>> res(n);

        priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

        vector<int> distance(n, INT_MAX);

        for(int i = 0; i < edges.size(); i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            int weigh = edges[i][2];

            res[src].push_back({dest, weigh});
            res[dest].push_back({src, 2 * weigh});
        }

        distance[0] = 0;
        pq.push({0, 0});

        bfs(pq, res, distance);

        return distance[n-1] == INT_MAX
               ? -1 : distance[n-1];
    }
};