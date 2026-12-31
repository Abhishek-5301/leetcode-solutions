
int find(int freq[]){
    int max = -1;
   
    for( int i = 0; i < 256; i++){
        if( freq[i] > max){
            max = freq[i];
        }
    }
    return max;
}




int characterReplacement(char* s, int k) {
    int high = 0;
    int low = 0;
    int n = strlen(s);
    int freq[256] = {0};
    int res = -1;



    for(high = 0; high < n; high++){
        freq[s[high]]++;
        int len = high - low + 1;
        int max_cnt = find(freq);
        int diff = len - max_cnt;

        while( diff > k){
            freq[s[low]]--;
            low++;

            max_cnt= find(freq);
            len = high- low + 1;
            diff = len - max_cnt;
        }

        len = high - low + 1;
        
        if(len > res){
            res = len;
        }
        


    }
    return res;
}
