class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> res(n+1);
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        vector<int> answer(queries.size(),0);
        for(int i =0;i< n-1;i++)
        {
            res[i].push_back(i+1);
        }
        for(int i =0;i<queries.size();i++)
        {
            res[queries[i][0]].push_back(queries[i][1]);
            vector<int> distance(n+1,INT_MAX);
            distance[0]=0;
            pq.push({0,0});
            while(!pq.empty())
            {
                pair<int,int> p = pq.top();
                pq.pop();
                int node = p.second;
                int d = p.first;
                if(d> distance[node])
                    continue;
                for(int j =0;j<res[node].size();j++)
                {
                    int neigh = res[node][j];
                    if(distance[neigh]>distance[node]+1)
                    {
                        distance[neigh]=distance[node]+1;
                        pq.push({distance[neigh],neigh});
                    }
                }
            }
            answer[i]=distance[n-1];
        }

        return answer;
    }
};