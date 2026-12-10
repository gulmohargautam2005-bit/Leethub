class Solution {
public:
    int bfs(queue<vector<int>>&q,vector<vector<bool>>& visited,vector<vector<char>> &maze,int (&x)[],int(&y)[],vector<int>& entrance,int &counter)
    {
        while(!q.empty())
        {
            
            vector <int> p = q.front();
            q.pop();
            if((p[0]==(int)maze.size()-1|| p[1]==(int)maze[0].size()-1 || p[0]==0 ||  p[1] ==0 )&& !(p[0]==entrance[0] && p[1]==entrance[1]))
                return p[2];
            
            for(int i =0;i<4;i++)
            {
               int r = p[0]+x[i];
               int c = p[1] +y[i];
               if(r<0 ||r>=maze.size()||c<0 || c>= maze[0].size()||maze[r][c]=='+'|| visited[r][c]==true)
                    continue;
                q.push({r,c,p[2]+1});
                visited[r][c]=true;
            }
            
        }
        return -1;
    }
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance) {
        int n = maze.size();
        int m =maze[0].size();
        int counter =1;
        vector<vector<bool>> visited(n,vector<bool> (m,false));
        queue<vector<int>>q;
        int x[4]={-1,1,0,0};
        int y[4]={0,0,1,-1};
        q.push({entrance[0],entrance[1],0});
        visited[entrance[0]][entrance[1]]=true;
        return bfs(q,visited,maze,x,y,entrance,counter);
       
       
    }
};