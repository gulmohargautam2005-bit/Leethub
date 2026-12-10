class Solution {
public:
   void dfs(int node,vector<vector<int>>&res,vector<bool> &visited,vector<int> &temp)
   {
        visited[node]=true;
        temp.push_back(node);
        for(int i =0;i<res[node].size();i++)
        {

            int neigh = res[node][i];
            if(visited[neigh]!=true)
            {
                dfs(neigh,res,visited,temp);
            }

        }
   }
    int minimumHammingDistance(vector<int>& source, vector<int>& target, vector<vector<int>>& allowedSwaps) {
        int n = source.size();
        vector<vector<int>> res(n+1);
        vector<bool> visited(n+1,false);
        vector<vector<int>> component;
        vector<int> temp;
        for(int i =0;i<allowedSwaps.size();i++)
        {
            int srcidx = allowedSwaps[i][0];
            int destidx = allowedSwaps[i][1];
            res[srcidx].push_back(destidx);
            res[destidx].push_back(srcidx);
        }
        int c =0;
        for(int i =0;i<source.size();i++)
        {
            if(visited[i]==false)
            {
                dfs(i,res,visited,temp);
                component.push_back(temp);
                temp.clear();
                c++;
            }
        }
        int result=0;
        if(c==0)
            return 0;
        else
        {
           
            for(int i =0;i<component.size();i++)
            {
                vector<int> sorteds;
                vector<int>sortedt;
                unordered_map<int,int> mp;
                vector<int> selectedcompo= component[i];
                for(int j =0;j<selectedcompo.size();j++)
                {
                    int idx = selectedcompo[j];
                    sorteds.push_back(source[idx]);
                    sortedt.push_back(target[idx]);
                }
                for(int i =0;i<sorteds.size();i++)
                {
                    mp[sorteds[i]]++;
                }
                for(int i =0;i<sortedt.size();i++)
                {
                    if(mp[sortedt[i]]>0)
                        mp[sortedt[i]]--;
                    else
                        result++;
                }
               
                sorteds.clear();
                sortedt.clear();

            }
        }
        return result;
        
        
    }
};