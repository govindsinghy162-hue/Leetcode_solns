
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark existing bulb coverage
        for (int i = 0; i < n; i++) {
            int v = lights[i];

            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int sum = 0;
        int ans = 0;

        // Check every position
        for (int i = 0; i < n; i++) {
            sum += diff[i];

            if (sum == 0) {
                ans++;

                // New bulb covers i, i+1, i+2
                sum++;
                diff[min(n, i + 3)]--;
            }
        }

        return ans;
    }
};
