class Solution {
public:
    int x[4]={-1,1,0,0};
    int y[4]={0,0,1,-1};
    int dfs(int i,int j , vector<vector<int>> &grid, vector<vector<bool>> & visited,int &sum)
    {
        visited[i][j]=true;
        sum = sum+grid[i][j];
        for(int k =0;k<4;k++)
        {
            int r = i+x[k];
            int c = j+y[k];
            if(r<0|| r>=grid.size()|| c<0|| c>=grid[0].size()||grid[r][c]==0|| visited[r][c]==true)
                continue;
            dfs(r,c,grid,visited,sum);
        }
        return sum;
    }
    int findMaxFish(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        int maxipro=0;
        int sum=0;
        vector<vector<bool>> visited(n,vector<bool>(m,false));
        for(int i =0;i< n;i++)
        {
            for(int j =0;j<m;j++)
            {
                if(visited[i][j]==false && grid[i][j]!=0)
                {
                    sum=0;
                    int a = dfs(i,j,grid,visited,sum);
                    if(a> maxipro)
                        maxipro =a;
                }
            }
        }
        return maxipro;
    }
};