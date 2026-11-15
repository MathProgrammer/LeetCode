#include <vector> 
#include <stack> 

using namespace std; 

class Solution 
{
    private: 
    int is_bit_set(int n, int bit)
    {
        return ( (n&(1 << bit)) != 0 );
    }
    
    public:
    long long countConsistent(vector<int>& nums) 
    {
        const int MAX_BITS = 30, oo = 1e9 + 9;
        stack <pair <int, int> > min_S;
        vector <int> left_min(nums.size()); 
        min_S.push(make_pair(-oo, -1));
        for(int i = 0; i < nums.size(); i++)
        {
            while(nums[i] < min_S.top().first)
            {
                min_S.pop();
            }

            left_min[i] = min_S.top().second; 
            min_S.push(make_pair(nums[i], i));
        }

        while(!min_S.empty())
        {
            min_S.pop();
        }

        min_S.push(make_pair(-oo, nums.size()));
        vector <int> right_min(nums.size()); 
        for(int i = nums.size() - 1; i >= 0; i--)
        {
            while(nums[i] <= min_S.top().first)
            {
                min_S.pop();
            }

            right_min[i] = min_S.top().second; 
            min_S.push(make_pair(nums[i], i));
        }

        
        vector <vector <int> > last_zero(nums.size(), vector <int> (MAX_BITS));
        for(int i = 0; i < nums.size(); i++)
        {
            for(int bit = 0; bit < MAX_BITS; bit++)
            {
                last_zero[i][bit] = (i > 0 ? last_zero[i - 1][bit] : -1); 
                
                if(!is_bit_set(nums[i], bit))
                {
                    last_zero[i][bit] = i; 
                }
            }
        }

        vector <vector <int> > next_zero(nums.size(), vector <int> (MAX_BITS)); 
        for(int i = nums.size() - 1; i >= 0; i--)
        {
            for(int bit = 0; bit < MAX_BITS; bit++)
            {
                next_zero[i][bit] = (i < nums.size() - 1 ? next_zero[i + 1][bit] : nums.size());
                
                if(!is_bit_set(nums[i], bit))
                {
                    next_zero[i][bit] = i;
                }
            }
        }

        long long good_subarrays = 0; 
        for(int i = 0; i < nums.size(); i++)
        {
            int left = left_min[i], right = right_min[i];
            for(int bit = 0; bit < MAX_BITS; bit++)
            {
                if(!is_bit_set(nums[i], bit))
                {
                    continue;
                }

                left = max(left, last_zero[i][bit]); 
                right = min(right, next_zero[i][bit]);
            }
            
            long long good_subarrays_here = (i - left)*1LL*(right - i);
            good_subarrays += good_subarrays_here;
        }
        
        return good_subarrays;
    }
};