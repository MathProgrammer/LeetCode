#include <vector> 

using namespace std; 

class SegmentTree 
{
    #define LEFT(n) (2*n) 
    #define RIGHT(n) (2*n + 1)
    
    private: 
    int no_of_elements; 
    vector <long long> sum, weighted_sum; 

    void update(int n, int left, int right, int position, int value)
    {
        if(right < position || position < left)
        {
            return;
        }

        if(left == right)
        {
            sum[n] = value; 
            weighted_sum[n] = value; 
            return;
        }
        
        int mid = (left + right)/2; 
        update(LEFT(n), left, mid, position, value); 
        update(RIGHT(n), mid + 1, right, position, value); 

        sum[n] = sum[LEFT(n)] + sum[RIGHT(n)];
        weighted_sum[n] = weighted_sum[LEFT(n)] + (mid - left + 1)*sum[RIGHT(n)] + weighted_sum[RIGHT(n)];

    }

    long long get_sum(int n, int left, int right, int query_left, int query_right)
    {
        if(right < query_left || query_right < left)
        {
            return 0;
        }

        if(query_left <= left && right <= query_right)
        {
            return (left - query_left)*sum[n] + weighted_sum[n];
        }

        int mid = (left + right)/2; 
        long long left_answer = get_sum(LEFT(n), left, mid, query_left, query_right); 
        long long right_answer = get_sum(RIGHT(n), mid + 1, right, query_left, query_right); 
        long long answer = left_answer + right_answer; 

        return answer;
    }
    
    public: 
    SegmentTree(int n)
    {
        no_of_elements = n;
        sum.resize(4*no_of_elements); 
        weighted_sum.resize(4*no_of_elements);
    }

    void update(int index, int value)
    {
        update(1, 0, no_of_elements - 1, index, value);
    }

    long long get_sum(int left, int right)
    {
        return get_sum(1, 0, no_of_elements - 1, left, right);
    }
};

class Solution 
{
    public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) 
    {
        SegmentTree segmentTree(nums.size()); 
        for(int i = 0; i < nums.size(); i++)
        {
            segmentTree.update(i, nums[i]); 
        }

        vector <long long> answer; 
        for(int q = 0; q < queries.size(); q++)
        {
            const int UPDATE = 1, GET_SUM = 2; 
            switch(queries[q][0])
            {
                case UPDATE : 
                {
                    int index = queries[q][1], value = queries[q][2];
                    segmentTree.update(index, value); 
                    break;
                }

                case GET_SUM : 
                {
                    int left = queries[q][1], right = queries[q][2]; 
                    answer.push_back(segmentTree.get_sum(left, right));
                    break;
                }
            }
        }
        
        return answer;
    }
};