#include <vector> 

using namespace std; 

class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) 
    {
        long long good_subarrays = 0, good_subarrays_here = 0; 
        for(int i = 0; i < nums.size(); i++)
        {
            int is_good = (minK <= nums[i] && nums[i] <= maxK);

            good_subarrays_here = (is_good ? 1 + good_subarrays_here : 0);
            good_subarrays += good_subarrays_here;
        }

        return good_subarrays;
    }
};