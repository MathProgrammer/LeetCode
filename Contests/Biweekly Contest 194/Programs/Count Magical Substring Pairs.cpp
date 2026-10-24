#include <vector> 
#include <algorithm> 

using namespace std; 

class Solution 
{
    #define all(v) (v).begin(), (v).end()
    
    public:
    long long countMagicalPairs(string s) 
    {
        const int NO_OF_ALPHABETS = 26; 
        vector <vector <int> > previous(s.size(), vector <int> (NO_OF_ALPHABETS, -1)); 
        for(int i = 0; i < s.size(); i++)
        {
            for(int alpha = 0; i > 0 && alpha < NO_OF_ALPHABETS; alpha++)
            {
                previous[i][alpha] = previous[i - 1][alpha];
            }

            previous[i][s[i] - 'a'] = i;
        }

        vector <vector <int> > next(s.size() + 1, vector <int> (NO_OF_ALPHABETS, s.size())); 
        for(int i = s.size() - 1; i >= 0; i--)
        {
            for(int alpha = 0; alpha < NO_OF_ALPHABETS; alpha++)
            {
                next[i][alpha] = next[i + 1][alpha];
            }

            next[i][s[i] - 'a'] = i;
        }

        long long good_triplets = 0;
        for(int j = 0; j < s.size() - 1; j++)
        {
            vector <int> previous_occurences, next_occurences; 
            for(int alpha = 0; alpha < NO_OF_ALPHABETS; alpha++)
            {
                if(previous[j][alpha] != -1)
                {
                    previous_occurences.push_back(previous[j][alpha]);
                }

                if(next[j + 1][alpha] != -1)
                {
                    next_occurences.push_back(next[j + 1][alpha]);
                }
            }

            sort(all(previous_occurences)); 
            reverse(all(previous_occurences));
            sort(all(next_occurences));

            vector <int> prefix_with_distinct(NO_OF_ALPHABETS + 1);
            for(int distinct_count = 1, i = 0; i < previous_occurences.size(); i++, distinct_count++)
            {
                int left = (i == previous_occurences.size() - 1 ? -1 : previous_occurences[i + 1]); 
                int right = previous_occurences[i];
                int segment_size = right - left;
                prefix_with_distinct[distinct_count] = segment_size;
            }

            vector <int> suffix_with_distinct(NO_OF_ALPHABETS + 1);
            for(int distinct_count = 1, i = 0; i < next_occurences.size(); i++, distinct_count++)
            {
                int left =  next_occurences[i]; 
                int right = (i == next_occurences.size() - 1 ? s.size() : next_occurences[i + 1]);
                int segment_size = right - left;
                suffix_with_distinct[distinct_count] = segment_size;
            }

            for(int alpha = 1; alpha <= NO_OF_ALPHABETS; alpha++)
            {
                good_triplets += prefix_with_distinct[alpha]*1LL*suffix_with_distinct[alpha];
            }
        }

        return good_triplets;
    }
};