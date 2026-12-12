class Solution {
public:
    void dfs(int node , vector<int>&edges,vector<int> &distance , vector<int> &visited)
    {
        visited[node]=true;
        int v = edges[node];
        if(v!=-1 && visited[v]==false)
        {
            distance[v]=1+distance[node];
            dfs(v,edges,distance,visited);
        }
    }
    int closestMeetingNode(vector<int>& edges, int node1, int node2) {
        int n = edges.size();
        vector<int> dist_1(n,INT_MAX);
        vector<int> dist_2(n,INT_MAX);
        dist_1[node1]=0;
        dist_2[node2]=0;
        vector<int>visited_1(n,false);
        vector<int> visited_2(n,false);
        dfs(node1,edges,dist_1,visited_1);
        dfs(node2,edges,dist_2,visited_2);
        int maxima = INT_MIN;
        int minima =INT_MAX;
        vector<int> result(n, INT_MAX);
        int mindistnode=-1;
        for(int i =0;i< dist_1.size();i++)
        {
            if(dist_1[i]==INT_MAX || dist_2[i]==INT_MAX)
                continue;
            result[i]=max(dist_1[i],dist_2[i]);
        }
        for(int i =0;i< result.size();i++)
        {
            if(minima > result[i])
            {
                minima = result[i];
                mindistnode =i;
            }
        }
        return mindistnode;
    }
};