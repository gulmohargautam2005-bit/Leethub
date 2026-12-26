class Solution {
public:
    void dfs(int box,vector<vector<int>>& containedBoxes,vector<bool> &visited,vector<int>& candies,vector<vector<int>>& keys,vector<int>& status,unordered_set<int> &found,int &totalcand)
    {
        if(visited[box])
            return ;
        if(status[box]==0)
        {
            found.insert(box);
            return ;
        }
        visited[box]=true;
        totalcand+=candies[box];
        for(int i =0;i< containedBoxes[box].size();i++)
        {
            int neigh = containedBoxes[box][i];
            dfs(neigh,containedBoxes,visited,candies,keys,status,found,totalcand);
        }
        for(int j =0;j< keys[box].size();j++)
        {
            int boxkey = keys[box][j];
            status[boxkey] = 1;  
            if(found.count(boxkey))
            {
                 dfs(boxkey,containedBoxes,visited,candies,keys,status,found,totalcand);
            }
        }
    }
    int maxCandies(vector<int>& status, vector<int>& candies, vector<vector<int>>& keys, vector<vector<int>>& containedBoxes, vector<int>& initialBoxes) {
        vector<bool> visited(status.size(),false);
        unordered_set<int> found;
        int totalcand =0;
        for(int i =0;i< initialBoxes.size();i++)
        {
            int box = initialBoxes[i];
            dfs(box,containedBoxes,visited,candies,keys,status,found,totalcand);

        }
        return totalcand;
        
    }
};