int lengthOfLongestSubstring(char* s) {
    // Store the last seen index + 1 of each ASCII character (0-127)
    int lastSeen[128] = {0};
    int maxLength = 0;
    int left = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        unsigned char c = s[right];

        // If the character was seen inside the current window, move 'left' past it
        if (lastSeen[c] > left) {
            left = lastSeen[c];
        }

        // Update the last seen position (stored as index + 1 to distinguish from default 0)
        lastSeen[c] = right + 1;

        // Calculate the current window length and update maxLength
        int currentLength = right - left + 1;
        if (currentLength > maxLength) {
            maxLength = currentLength;
        }
    }

    return maxLength;
}