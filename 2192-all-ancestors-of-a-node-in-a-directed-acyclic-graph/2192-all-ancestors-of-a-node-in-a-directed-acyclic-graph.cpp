class Solution {
public:
    vector<vector<int>> getAncestors(int n, vector<vector<int>>& edges) {
        vector<vector<int>> res(n);
        queue<int> q;
        unordered_map<int,int> indegree;
        map<int,vector<int>>mp;
        vector<vector<int>> result;
        for(int i =0;i<edges.size();i++)
        {
            int src =edges[i][0];
            int dest = edges[i][1];
            res[src].push_back(dest);
            indegree[dest]++;
        }
        for(int i =0;i<n;i++)
        {
            if(indegree[i]==0)
            {
                q.push(i);
                mp[i]={};
            }
        }
        while(!q.empty())
        {
            int curr = q.front();
            q.pop();
            for(int i =0;i<res[curr].size();i++)
            {
                int neigh = res[curr][i];
                indegree[neigh]--;
                if(find(mp[neigh].begin(),mp[neigh].end(),curr)==mp[neigh].end())
                {
                    mp[neigh].push_back(curr);
                }
                for(auto ch:mp[curr])
                {
                    if(find(mp[neigh].begin(),mp[neigh].end(),ch)==mp[neigh].end())
                    {
                        mp[neigh].push_back(ch);
                    }
                }
                if(indegree[neigh]==0)    
                    q.push(neigh);
            }
          
        }
        for(auto& ch : mp)
        {
            sort(ch.second.begin(), ch.second.end());
            result.push_back(ch.second);
        }
        return result;
      
        return result;

    }
};