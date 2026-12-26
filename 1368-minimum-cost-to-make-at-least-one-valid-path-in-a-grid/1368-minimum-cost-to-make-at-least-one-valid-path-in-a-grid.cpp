class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> dir ={{0,1},{0,-1},{1,0},{-1,0}};
        priority_queue<vector<int>,vector<vector<int>> ,greater<vector<int>>> pq;
        vector<vector<int>> distance(m,vector<int>(n,INT_MAX));
        pq.push({0,0,0});
        distance[0][0]=0;
        while(!pq.empty())
        {
            vector<int> curr = pq.top();
            pq.pop();
            int currcost = curr[0];
            int i= curr[1];
            int j = curr[2];
            
            for(int k =0;k<4;k++)
            {
                int r = i +dir[k][0];
                int c = j + dir[k][1];
                if(r < 0 || r >= m || c < 0 || c >= n) continue;
                int dircost = (grid[i][j]==k+1? 0:1);
                int newcost = currcost +dircost;
                if(distance[r][c]>newcost)
                {
                    pq.push({newcost,r,c});
                    distance[r][c]=newcost;
                }
            }
        }
        return distance[m-1][n-1];
    }
};