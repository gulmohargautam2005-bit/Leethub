class Solution {
public:
 bool isprime(int x)
    {
        if(x <= 1)
            return false;

        for(int i = 2; i * i <= x; i++)
        {
            if(x % i == 0)
                return false;
        }

        return true;
    }
    int minJumps(vector<int>& nums) {
        int maxEL =0;
        int steps=0;
        int n = nums.size();
        for(int i =0;i<n;i++)
        {
            maxEL = max(maxEL,nums[i]);
        }
        unordered_map<int,vector<int>> mp;
        for(int i =0;i<n;i++)
        {
            mp[nums[i]].push_back(i);
        }
        vector<bool> visited(n,false);
        queue<int> pq;
        pq.push(0);
        visited[0]=true;
        unordered_set<int> processed;
        while(!pq.empty())
        {
            int size = pq.size();
            while(size--)
            {
                int i = pq.front();
                pq.pop();
                if(i == n-1)
                    return steps;
                if(i-1>=0 && visited[i-1]==false)
                {
                    pq.push(i-1);
                    visited[i-1]=true;
                }
                if(i+1<n && visited[i+1]==false)
                {
                    pq.push(i+1);
                    visited[i+1]=true;
                }
                
                if(processed.contains(nums[i]) || !isprime(nums[i]))
                    continue;

                processed.insert(nums[i]);
                
               int p = nums[i];

                for(int j = p; j <= maxEL; j += p)
                {
                    if(!mp.contains(j))
                        continue;

                    for(auto x : mp[j])
                    {
                        if(visited[x] == false)
                        {
                            visited[x] = true;
                            pq.push(x);
                        }
                    }
                }
                                
            }
            steps++;
        }
        return steps;
    }
};