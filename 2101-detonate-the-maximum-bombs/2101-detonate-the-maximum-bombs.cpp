class Solution {
public:
void dfs(int u, vector<vector<int>>& adj, vector<bool>& visited, int& cnt)
   {
        visited[u] = true;
        cnt++;
        for(int v : adj[u])
            if(!visited[v])
                dfs(v, adj, visited, cnt);
   }
    int maximumDetonation(vector<vector<int>>& bombs) {
         int n = bombs.size();
        vector<vector<int>> adj(n);

        for(int i = 0; i < n; i++)
        {
            long long a = bombs[i][0];
            long long b = bombs[i][1];
            long long r = bombs[i][2];

            for(int j = 0; j < n; j++)
            {
                if(i == j) continue;
                long long dx = a - bombs[j][0];
                long long dy = b - bombs[j][1];
                if(dx*dx + dy*dy <= r*r)
                    adj[i].push_back(j);    
            }
        }
            int maxi = 0;
        for(int i = 0; i < n; i++)
        {
            vector<bool> visited(n, false);
            int cnt = 0;
            dfs(i, adj, visited, cnt);
            maxi = max(maxi, cnt);
        }
        return maxi;
    }
};