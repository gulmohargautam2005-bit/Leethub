class Solution {
public:
    void rotate(string &curr,int b)
    {
        reverse(begin(curr),end(curr));
        reverse(begin(curr),begin(curr)+b);
        reverse(begin(curr)+b,end(curr));
    }
    void bfs(string &smallest , int a , int b,queue<string>&pq, unordered_set<string>& visited)
    {
        while(!pq.empty())
        {
            string st = pq.front();
            pq.pop();
            if(smallest >st)
                smallest = st;
            string temp =st;
            string  curr = st;
            for(int i=1;i<st.size();i=i+2)
            {
                int d=((temp[i]-'0')+a)%10;
                temp[i]= d+'0';
            }
            if(visited.find(temp)==visited.end())
            {
                pq.push(temp);
                visited.insert(temp);
            }
            rotate(curr,b);
            if(visited.find(curr)==visited.end())
            {
                pq.push(curr);
                 visited.insert(curr);
            }
        }
    }
    string findLexSmallestString(string s, int a, int b) {
        unordered_set<string> visited;
        queue<string> pq;
        string smallest = s;
        pq.push(s);
        visited.insert(s);
        bfs(smallest,a,b,pq,visited);
        return smallest;

    }
};