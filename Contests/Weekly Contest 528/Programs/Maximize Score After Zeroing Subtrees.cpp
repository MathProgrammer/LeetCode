#include <vector> 
using namespace std; 

class Solution 
{
    private: 
    void dfs(int v, vector <vector <int> > &tree, vector <int> &op, vector <int> &score, vector <int> &sum)
    {
        sum[v] = score[v];
        
        const int oo = 1e9, ZERO = 0, ONE = 1;
        int min_sum = oo;
        for(int child_v : tree[v])
        {
            dfs(child_v, tree, op, score, sum);

            sum[v] += sum[child_v];
            min_sum = min(min_sum, sum[child_v]);
        }

        if(tree[v].size() > 0 && op[v] == ZERO && min_sum < 0)
        {
            sum[v] -= min_sum;
        }

        if(tree[v].size() > 0 && op[v] == ONE)
        {
            sum[v] -= min_sum;
        }
    }
    
    public:
    int maxScore(vector<int>& parent, vector<int>& op, vector<int>& score) 
    {
        int no_of_vertices = parent.size(); 
        vector <vector <int> > tree(no_of_vertices); 
        for(int v = 1; v < no_of_vertices; v++)
        {
            tree[parent[v]].push_back(v);
        }

        vector <int> sum(no_of_vertices);
        dfs(0, tree, op, score, sum);

        return sum[0];
    }
};