class Solution {
public:

    int dfs(priority_queue<pair<long long,char>,vector<pair<long long,char>>,greater<pair<long long,char>>> &pq,char & target,unordered_map<char,vector<pair<char,long long>>>&res,long long & minicost,long long &mini,vector<int> & distance)
    {
       while(!pq.empty())
       {
                pair<long long,char> p = pq.top();
                 pq.pop(); 
                long long d = p.first;
                char node = p.second;
                 if(d>distance[(int)node])
                    continue;
                for(auto ch : res[node])
                {
                   char curr = ch.first;
                   int weigh = ch.second;
                   if(d+weigh<distance[(int)curr])
                   {
                      pq.push({d+weigh,curr});
                      distance[(int)curr]= d+weigh;
                   }
                    
                }
       }
       return distance[(int)target];
    }
    long long minimumCost(string source, string target, vector<char>& original, vector<char>& changed, vector<int>& cost) {
        int n= source.size();
        unordered_set<char> visited;
        unordered_map<char,vector<pair<char,long long>>>res;
        vector<int> distance (100,INT_MAX);
        vector<vector<long long>> memo(128, vector<long long>(128, -2));
        priority_queue<pair<long long,char>,vector<pair<long long,char>>,greater<pair<long long,char>>> pq;
        long long minicost =0;
        long long mini=INT_MAX;
        for(int i =0;i<changed.size();i++)
        {
            char src = original[i];
            char dest = changed[i];
            long long weigh=cost[i];
            res[src].push_back({dest,weigh});
        }
        long long result =0;
        for(int i =0;i< source.size();i++)
        {
                int s = source[i], t = target[i];

                if(memo[s][t] == -2)
                {
                    mini =INT_MAX;
                    minicost =0;
                    unordered_set<char> visited;


                    pq.push({0,source[i]});
                    distance.assign(128,INT_MAX);
                    distance[(int)source[i]]=0;
                    mini = dfs(pq,target[i],res,minicost,mini,distance);
                    memo[s][t] = (mini == INT_MAX) ? -1 : mini;
                }
                   if(memo[s][t] == -1)
                        return -1;
                    result += memo[s][t];
                        }
        return result;
        
    }
};