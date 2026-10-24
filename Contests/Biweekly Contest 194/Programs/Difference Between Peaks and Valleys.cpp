#include <vector> 

using namespace std; 

class Solution {
public:
    int peakValleyDifference(vector<int>& nums) 
    {
        int peaks = 0, valleys = 0; 
        for(int i = 1; i + 1 < nums.size(); i++)
        {
            if(nums[i - 1] < nums[i] && nums[i] > nums[i + 1])
            {
                peaks += nums[i];
            }

            if(nums[i - 1] > nums[i] && nums[i] < nums[i + 1])
            {
                valleys += nums[i];
            }
        }

        return peaks - valleys;
    }
};