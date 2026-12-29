class DSU{
    public:
    vector<int> parent ;
    vector< int> rank;
    int components=0;
    DSU(int n)
    {
    parent.resize(n);
    rank.resize(n,0);
    for(int i =0;i< n;i++)
    {
        parent[i]=i;
    }
    components = n;
    }
    int find(int x)
    {
        if(parent[x]==x)
            return x;
        return parent[x]=find(parent[x]);
    }
    void unite(int x, int y )
    {
        int parent_u = find(x);
        int parent_v = find(y);
        if(parent_u == parent_v)
            return;
        else if(rank[parent_u]<rank[parent_v])
        {
            parent[parent_u]=parent[parent_v];
        }
        else if(rank[parent_u]>rank[parent_v])
        {
            parent[parent_v]=parent[parent_u];
        }
        else
        {
            parent[parent_v]=parent[parent_u];
            rank[parent_u]++;
        }
            components--;           
     }
     bool issingle()
     {
        return components==1;
     }
};

class Solution {
public:
            
    int maxNumEdgesToRemove(int n, vector<vector<int>>& edges) {
        DSU alice(n);
        DSU bob(n);
         auto lambda = [](vector<int> &vec1 , vector<int> & vec2)
         {
            return vec1[0]>vec2[0];
         };
         sort(edges.begin(),edges.end(),lambda);
         int edgecount =0;
        
         for(int i =0;i< edges.size();i++)
         {
            int type = edges[i][0];
            int u = edges[i][1]-1;
            int v = edges[i][2]-1;
            if( type == 3)
            {
                 bool flag = false;
                if(alice.find(u)!=alice.find(v))
                {
                    flag = true;
                    alice.unite(u,v);
                }
                if(bob.find(u)!=bob.find(v))
                {
                    flag = true;
                    bob.unite(u,v);
                }
                if(flag == true)
                    edgecount++;
            }
            else if(type==2)
            {
                if(bob.find(u)!=bob.find(v))
                {
                    bob.unite(u,v);
                    edgecount++;
                }
            }
            else if(type==1)
            {
                if(alice.find(u)!=alice.find(v))
                {
                    alice.unite(u,v);
                    edgecount++;
                }
            }
         }
         if(alice.issingle()==true && bob.issingle()==true)
         {
            return edges.size()-edgecount;
         }
        return -1;
    }
};