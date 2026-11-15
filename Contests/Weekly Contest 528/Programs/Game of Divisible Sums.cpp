#include <vector> 
using namespace std; 

class Solution {
public:
    long long maxDifference(vector<int>& nums) 
    {
        const int ALICE = 0, BOB = 1;
        long long sum = 0;
        vector <vector <long long> > score(nums.size(), vector <long long> (2, 0)); 
        for(int i = nums.size() - 1; i >= 0; i--)
        {
            sum += nums[i];
            for(int player = ALICE; player <= BOB; player++)
            {
                if(i == nums.size() - 1)
                {
                    score[i][player] = nums[i]; 
                    continue;
                }

                if(i == nums.size() - 2)
                {
                    score[i][player] = nums[i] + nums[i + 1]; 
                    continue;
                }

                 int other_player = (player == ALICE ? BOB : ALICE);
                long long option_1 = nums[i] + 
                    (nums[i]%3 == 0 ? -score[i + 1][other_player] : score[i + 1][player]);
                long long option_2 = nums[i] + nums[i + 1] + 
                    ((nums[i] + nums[i + 1])%3 == 0 ? 
                    -score[i + 2][other_player] : score[i + 2][player]);

                score[i][player] = max(option_1, option_2);
            }
        }

        return score[0][ALICE];
    }
};