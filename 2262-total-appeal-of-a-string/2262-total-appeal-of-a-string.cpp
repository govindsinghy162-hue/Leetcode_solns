
class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        vector<int> last(26, -1);

        for (int i = 0; i < s.size(); i++) {
            int ch = s[i] - 'a';

            ans += (i - last[ch]) * (s.size() - i);
            last[ch] = i;
        }

        return ans;
    }
};
