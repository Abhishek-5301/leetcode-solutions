int longestOnes(int* nums, int numsSize, int k) {
    int low = 0;
    int zeros = 0;
    int max_len = 0;

    // Expand the window using 'high'
    for (int high = 0; high < numsSize; high++) {
        if (nums[high] == 0) {
            zeros++;
        }

        // If zeros exceed k, shrink the window from the left using 'low'
        while (zeros > k) {
            if (nums[low] == 0) {
                zeros--;
            }
            low++;
        }

        // Current window [low, high] is guaranteed to be valid
        int current_len = high - low + 1;
        if (current_len > max_len) {
            max_len = current_len;
        }
    }

    return max_len;
}