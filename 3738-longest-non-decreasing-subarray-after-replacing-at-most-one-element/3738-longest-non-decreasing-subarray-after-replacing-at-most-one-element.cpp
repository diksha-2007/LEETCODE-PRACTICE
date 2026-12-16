class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> prefix(n, 1), suffix(n, 1);

        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1])
                prefix[i] = prefix[i - 1] + 1;
        }

        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1])
                suffix[i] = suffix[i + 1] + 1;
        }

        int ans = 1;

        // Already non-decreasing subarray
        for (int i = 0; i < n; i++) {
            ans = max(ans, prefix[i]);
        }

        // Try replacing each element
        for (int i = 0; i < n; i++) {

            int left = (i > 0) ? prefix[i - 1] : 0;
            int right = (i < n - 1) ? suffix[i + 1] : 0;

            if (i > 0 && i < n - 1 &&
                nums[i - 1] > nums[i + 1]) {

                ans = max(ans, max(left, right) + 1);
            }
            else {
                ans = max(ans, left + right + 1);
            }
        }

        return min(ans, n);
    }
};