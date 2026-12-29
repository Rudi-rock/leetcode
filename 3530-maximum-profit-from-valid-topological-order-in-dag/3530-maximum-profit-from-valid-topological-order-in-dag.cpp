class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (auto& e : edges) pre[e[1]] |= 1 << e[0];

        vector<int> dp(1 << n, -1);   // -1 = unreachable
        dp[0] = 0;

        for (int mask = 0; mask < (1 << n); mask++) {
            if (dp[mask] < 0) continue;

            int pos = __builtin_popcount(mask) + 1;
            int rem = ((1 << n) - 1) ^ mask;

            while (rem) {
                int v = __builtin_ctz(rem);
                rem &= rem - 1;

                if ((mask & pre[v]) != pre[v]) continue;

                int next = mask | (1 << v);
                dp[next] = max(dp[next], dp[mask] + score[v] * pos);
            }
        }
        return dp[(1 << n) - 1];
    }
};
