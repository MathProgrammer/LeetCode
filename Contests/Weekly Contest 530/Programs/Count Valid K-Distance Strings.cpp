class Solution {
public:
    int countValidStrings(int n, int k) 
    {
        const int MOD = 1e9 + 7; 
        long long answer = 1; 
        for(int i = 0; i < n; i++)
        {
            answer *= (i < k ? 26 : 25);
            answer %= MOD;
        }

        return answer;
    }
};