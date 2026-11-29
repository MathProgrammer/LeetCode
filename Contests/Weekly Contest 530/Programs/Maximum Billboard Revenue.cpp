#include <vector> 
#include <algorithm> 

using namespace std; 

class Solution {
public:
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) 
    {        
        int no_of_elements = positions.size(); 
        vector <long long> prefix_sum(no_of_elements); 
        prefix_sum[0] = revenue[0];
        for(int i = 1; i < no_of_elements; i++)
        {
            int last_index = upper_bound(positions.begin(), positions.end(), positions[i] - gap - 1) - positions.begin();
            if(last_index >= 0 && positions[i] - gap < positions[last_index])
            {
                last_index--;
            }
            prefix_sum[i] = revenue[i] + (last_index >= 0 ? prefix_sum[last_index] : 0);

            prefix_sum[i] = max(prefix_sum[i], prefix_sum[i - 1]);
        }

        vector <long long> suffix_sum(no_of_elements + 2, 0); 
        for(int i = no_of_elements - 1; i >= 0; i--)
        {
            int next_index = upper_bound(positions.begin(), positions.end(), positions[i] + gap - 1) - positions.begin(); 
            suffix_sum[i] = max(suffix_sum[i + 1], revenue[i] + suffix_sum[next_index]);
        }

        gap *= 2; 
        long long answer = suffix_sum[0];
        for(int i = 0; i < no_of_elements; i++)
        {
            long long answer_here = boost*1LL*revenue[i];

            int prefix_index = upper_bound(positions.begin(), positions.end(), positions[i] - gap - 1) - positions.begin(); 
            if(prefix_index >= 0 && positions[i] - gap < positions[prefix_index])
            {
                prefix_index--;
            }
            answer_here += (prefix_index >= 0 ? prefix_sum[prefix_index] : 0);

            int suffix_index = upper_bound(positions.begin(), positions.end(), positions[i] + gap - 1) - positions.begin(); 
            answer_here += suffix_sum[suffix_index];

            answer = max(answer, answer_here);
        }
        
        return answer;
    }
};