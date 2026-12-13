class Solution {
public:
    int findChampion(int n, vector<vector<int>>& edges) {
        vector<vector<int>> res(n);
        unordered_map<int,int> indegree;
        for(int i = 0; i < n; i++)
        {
            indegree[i] = 0;
        }
        for(int i =0;i<edges.size();i++)
        {
            int src = edges[i][0];
            int dest = edges[i][1];
            res[src].push_back(dest);
            indegree[dest]++;
        }
        int c=0;
        int a=0;
        for(auto ch: indegree)
        {
            if(ch.second==0)
            {
                 a=ch.first;
                 c++;
            }
            
        }
        if(c==1)
            return a;
        else
            return -1;
        
    }
};