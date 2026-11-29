#include <vector> 
#include <set> 

using namespace std; 

class Solution 
{
    private: 
    int reverse(int n)
    {
        int answer = 0; 
        while(n > 0)
        {
            int digit = n%10; 
            answer = answer*10 + digit;
            n /= 10;
        }

        return answer;
    }
    
    public:
    int findMirrorException(vector<int>& nums) 
    {
        set <int> S; 
        for(int n : nums)
        {
            S.insert(n);
        }

        int answer = -1; 
        for(int n : S)
        {
            if(S.count(reverse(n)) == 0)
            {
                answer = n;
            }
        }

        return answer;
    }
};