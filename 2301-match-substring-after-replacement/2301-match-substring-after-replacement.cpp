
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        unordered_map<char, unordered_set<char>> mp;

        for (auto &m : mappings) {
            mp[m[0]].insert(m[1]);
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool flag = true;

            for (int j = 0; j < m; j++) {

                if (s[i + j] == sub[j]) {
                    continue;
                }

                if (mp[sub[j]].count(s[i + j]) == 0) {
                    flag = false;
                    break;
                }
            }

            if (flag) return true;
        }

        return false;
    }
};
