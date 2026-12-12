class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int first = 0, second = 0;

        for (int x : nums) {
            int v = abs(x);
            if (v >= first) {
                second = first;
                first = v;
            } else if (v > second) {
                second = v;
            }
        }

        return 100000LL * first * second;
    }
};