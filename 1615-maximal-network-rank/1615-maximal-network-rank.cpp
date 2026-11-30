class Solution {
public:
    int maximalNetworkRank(int n, vector<vector<int>>& roads) {
        unordered_map<int,unordered_set<int>> res(n);
        int maxi = INT_MIN;
        int total = 0;
        for(int i =0;i< roads.size();i++)
        {
            int src = roads[i][0];
            int dest = roads[i][1];
            res[src].insert(dest);
            res[dest].insert(src);
        }
        for(int i=0;i<n;i++)
        {
            for(int j = i+1;j<n;j++)
            {
                int rand_i=res[i].size();
                int rand_j = res[j].size();
                total = rand_i+rand_j;
                if(res[i].find(j)!=res[i].end())
                    total =total-1;
                maxi = max(maxi,total);
            }
    
        }
        return maxi;
    }
};