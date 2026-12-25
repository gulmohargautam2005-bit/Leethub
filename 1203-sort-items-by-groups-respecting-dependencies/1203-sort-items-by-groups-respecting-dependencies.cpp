class Solution {
public:
    vector<int> topo(unordered_map<int,vector<int>>&res,vector<int> &indegree,vector<int> &ans,int& n)
    {
        queue<int> q;
        
        for(int i =0;i<n;i++)
        {
            if(indegree[i]==0)
            {
                q.push(i);
            }
        }
        while(!q.empty())
        {
            int node = q.front();
            q.pop();
            ans.push_back(node);
            for(int neigh: res[node])
            {
                indegree[neigh]--;
                if (indegree[neigh]==0){
                    q.push(neigh);
                }

            }
        }
        return ans;
    }
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        unordered_map<int,vector<int>> itemgraph;
        unordered_map<int,vector<int>> groupgraph;
        vector<int> itemindegree(n,0);

        for(int i =0;i< n;i++)
        {
            if(group[i]==-1)
               group[i]= m++;
        }
         vector<int> groupindegree(m,0);
        for(int i =0;i<n;i++)
        {
            itemgraph[i]=vector<int> ();
        }
        for(int i =0;i<m;i++)
        {
            groupgraph[i]=vector<int>();
        }
        for(int i =0;i< n;i++)
        {
            for(auto prev:beforeItems[i])
            {
                itemgraph[prev].push_back(i);
                itemindegree[i]++;

                int previtemgroup= group[prev];
                int curritemgroup= group[i];
                if(previtemgroup!=curritemgroup)
                {
                    groupgraph[previtemgroup].push_back(curritemgroup);
                    groupindegree[curritemgroup]++;
                }
            }
        }
        vector<int> ans;
        vector <int> graphorder = topo(groupgraph,groupindegree,ans,m);
        ans.clear();
        vector <int> itemorder =  topo(itemgraph,itemindegree,ans,n);
        unordered_map<int,vector<int>> grouptoitem;
        for( auto item:itemorder )
        {
            int x = group[item];
            grouptoitem[x].push_back(item);
        }
        if (graphorder.size() < m || itemorder.size() < n) return {};
        vector<int> result ;
        for(auto group: graphorder)
        {
            result.insert(result.end(),grouptoitem[group].begin(),grouptoitem[group].end());
        }
        return result;
        
    }
};