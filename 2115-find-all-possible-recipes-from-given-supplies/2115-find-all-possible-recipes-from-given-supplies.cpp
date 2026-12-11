class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map <string,vector<int>>mp;
        unordered_set<string> st(supplies.begin(),supplies.end());
        queue<int> q;
        unordered_map<int,int>indegree;
        vector<string> ans;
        for(int i =0;i<recipes.size();i++)
        {
            for(int j =0;j<ingredients[i].size();j++)
            {
                string ing = ingredients[i][j];
                if(st.find(ing)==st.end())
                    {
                        mp[ing].push_back(i);
                        indegree[i]++;
                    }
            }
        }
        for(int i =0;i<recipes.size();i++)
        {
            if(indegree[i]==0)
                q.push(i);
        }
        while(!q.empty())
        {
            int i = q.front();
            q.pop();
            string curr = recipes[i];
            ans.push_back(curr);
            for(int &idx:mp[curr])
            {
                indegree[idx]--;
                if(indegree[idx] == 0)
                    q.push(idx);
            }

        }
        return ans;
    }
};