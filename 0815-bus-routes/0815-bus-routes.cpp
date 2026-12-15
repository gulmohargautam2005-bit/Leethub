class Solution {
public:
    int bfs(queue<int> &pq,int target,unordered_map<int,vector<int>>&mp,vector<int>&visited,int & sum,vector<vector<int>>& routes)
    {
        while(!pq.empty())
        {
            int sz = pq.size();

            while (sz--)
            {
                    int node = pq.front();
                    pq.pop();
                    vector<int > curr = mp[target];
                    if(find(curr.begin(),curr.end(),node)!=curr.end())
                        return sum;
                    for(auto &x:routes[node])
                    {
                        int neigh = x;
                        for( auto &ch : mp[neigh])
                        {
                            if(visited[ch]==false)
                                {
                                    pq.push(ch);
                                    visited[ch]=true;
                                
                                }
                        }
                        mp[neigh].clear();
                    
                    }
            }
            sum = sum+1;
        }
        return -1;
    }
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        unordered_map<int,vector<int>> mp;
        int sum =1;
        int mini =INT_MAX;
        if(source == target)
            return 0;
        for(int i =0;i< routes.size();i++)
        {
            for(int j =0;j<routes[i].size();j++)
            {
                mp[routes[i][j]].push_back(i);
            }
        }
        queue<int> pq;
        vector<int> visited(routes.size(), false);
        for (auto& x : mp[source])
        {
            pq.push(x);
            visited[x] = true;
        }

        return bfs(pq, target, mp, visited, sum, routes);
       
    }
};