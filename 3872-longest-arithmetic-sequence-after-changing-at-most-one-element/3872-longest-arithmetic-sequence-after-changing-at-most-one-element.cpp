class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        // L[i]: longest arithmetic subarray ending at i
        // R[i]: longest arithmetic subarray starting at i
        vector<int> L(n, 1), R(n, 1);
        for (int i = 1; i < n; i++)
            L[i] = (i >= 2 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;
        for (int i = n - 2; i >= 0; i--)
            R[i] = (i + 2 < n && nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;

        int ans = 2;
        for (int i = 0; i < n; i++) {
            ans = max(ans, L[i]);
            // replace nums[i] to extend the run ending at i-1
            if (i >= 1) ans = max(ans, L[i - 1] + 1);
            // replace nums[i] to extend the run starting at i+1
            if (i + 1 < n) ans = max(ans, R[i + 1] + 1);
            // replace nums[i] to bridge both sides
            if (i >= 1 && i + 1 < n) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int l = (i >= 2 && nums[i - 1] - nums[i - 2] == d) ? L[i - 1] : 1;
                    int r = (i + 2 < n && nums[i + 2] - nums[i + 1] == d) ? R[i + 1] : 1;
                    ans = max(ans, l + 1 + r);
                }
            }
        }
        return ans;
    }
};