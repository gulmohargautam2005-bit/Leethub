class Solution {
public:
    bool cycledfs(int i , int j , int pi, int pj, vector<vector<char>> &grid, vector<vector<bool>>&visited,int (&x)[],int (&y)[])
    {
        if(visited[i][j]==true)
            return true;
        visited[i][j]=true;
        for(int k =0;k<4;k++)
        {
            int a = i+x[k];
            int b = j+y[k];
            if(a<0 || a>=grid.size() || b<0 || b>=grid[0].size()||grid[a][b]!=grid[pi][pj])
                continue;
            if(a ==pi && b ==pj)
                continue;
            if(cycledfs(a,b,i,j,grid,visited,x,y))
                return true;
        }
        return false;
    }
    bool containsCycle(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int x[4]={0,0,1,-1};
        int y[4]={-1,1,0,0};
        vector<vector<bool>> visited(m,vector<bool>(n,false));
        for(int i =0;i<m;i++)
        {
            for(int j =0;j<n ;j++)
            {
                if(visited[i][j]== false  && cycledfs(i,j,i,j,grid,visited,x,y))
                    return true;
            }
        }
        return false;
    }
};