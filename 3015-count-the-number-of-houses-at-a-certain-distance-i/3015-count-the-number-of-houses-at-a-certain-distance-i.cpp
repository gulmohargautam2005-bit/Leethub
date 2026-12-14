class Solution {
public:
    vector<int> countOfPairs(int n, int x, int y) {
        vector<vector<int>> res(n+1);
        vector<int> ans(n,0);
        queue<int> pq;
        for(int i =1;i<n;i++)
        {
            res[i].push_back(i+1);
            res[i+1].push_back(i);
        }
        res[x].push_back(y);
        res[y].push_back(x);
        for(int i =1;i<=n;i++)
        {
            vector<int> distance(n+1,INT_MAX);
            pq.push(i);
            distance[i]=0;
            while(!pq.empty())
            {
                int node = pq.front();
                pq.pop();
                for(int j =0;j<res[node].size();j++)
                {
                    int neigh = res[node][j];
                    if(distance[neigh]==INT_MAX)
                    {
                        distance[neigh]=distance[node]+1;
                        pq.push(neigh);
                    }
                }
            }
            for(int k =1;k<=n;k++)
            {
                if(i!=k)
                    ans[distance[k]-1]++;

            }
        }
        return ans;
    }
};