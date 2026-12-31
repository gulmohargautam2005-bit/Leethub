class Solution {
public:
    vector<int> parent;
    vector<int> rank;
    int find(int x)
    {
        if(parent[x]==x)
            return x;
        return parent[x]=find(parent[x]);
    }
    void unite(int x,int y)
    {
        int parent_u = find(x);
        int parent_v = find(y);
        if(parent_u == parent_v)
            return;
        if(rank[parent_u]< rank[parent_v])
        {
            parent[parent_u]= parent_v;
       
        }
        else if(rank[parent_u]> rank[parent_v])
        {
            parent[parent_v]= parent_u;
        }
        else
        {
             parent[parent_v]= parent_u;
             rank[parent_u]++;
        }
    }
    vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edgeList, vector<vector<int>>& queries) {
        for(int i =0;i< queries.size();i++)
        {
            queries[i].push_back(i);
        }
        auto lambda=[](vector<int>&vec1 ,vector<int> &vec2)
        {
            return vec1[2]<vec2[2];
        };
        auto lambda2=[](vector<int>&vec1 ,vector<int> &vec2)
        {
            return vec1[2]<vec2[2];
        };
        sort(queries.begin(),queries.end(),lambda);
        sort(edgeList.begin(),edgeList.end(),lambda2);
        parent.resize(n);
        rank.resize(n,0);
        for(int i =0;i<n;i++)
        {
            parent[i]=i;
        }
        int k =0;
        int j =0;
        vector<bool> result(queries.size());
        for(auto &q: queries)
        {
            while(j<edgeList.size() && edgeList[j][2]<q[2])
            {
                unite(edgeList[j][0],edgeList[j][1]);
                j++;
            }
            result[q[3]] = find(q[0]) == find(q[1]);
        }
     
        return result;
    }
};