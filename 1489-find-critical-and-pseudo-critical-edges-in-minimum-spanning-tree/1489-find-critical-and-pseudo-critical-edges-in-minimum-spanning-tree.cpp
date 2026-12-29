class Solution {
public:
     class unionfind{
        public:
         vector<int> parent;
         vector<int> rank;
            unionfind(int n)
            {
                parent.resize(n);
                rank.resize(n,0);
                for(int i =0;i<n;i++)
                {
                    parent[i]=i;
                }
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
                        
            }
     };
    int krushkal(int n,vector<vector<int>> & edges,int skip,int add)
   {
       int sum =0;
       unionfind uf(n);
       if(add != -1)
       {
          uf.unite(edges[add][0],edges[add][1]);
          sum += edges[add][2];
       }
       for(int i =0;i< edges.size();i++)
       {
           if(skip ==i)
                continue;
           int u = edges[i][0];
           int v = edges[i][1];
           int wt = edges[i][2];
           
           int parent_u = uf.find(u);
           int parent_v = uf.find(v);
           
           if(parent_u != parent_v)
           {
               uf.unite(u,v);
               sum+= wt;
           }
       }

           for(int i=0;i< n;i++)
           {
             if(uf.find(i)!= uf.find(0))
                return INT_MAX;
           }
       
       return sum;
   }
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        int N =n;
          vector<int> critical, seudo;
        for(int i =0;i< edges.size();i++)
        {
            edges[i].push_back(i);
        }
                auto comparator=[](vector<int> &vec1,vector<int> &vec2){
            return vec1[2]<vec2[2];
        };
         sort(edges.begin(),edges.end(),comparator);

        int mst_wt = krushkal(n,edges,-1,-1);
        for(int i =0;i< edges.size();i++)
        {
            if(mst_wt != krushkal(n,edges,i,-1))
                critical.push_back(edges[i][3]);
            else if(mst_wt == krushkal(n,edges,-1,i))
                seudo.push_back(edges[i][3]);
        }
        return {critical, seudo};
    }
};