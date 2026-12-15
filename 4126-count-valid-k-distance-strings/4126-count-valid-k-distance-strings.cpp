class Solution {
public:
    int countValidStrings(int n, int k) {
        int MOD = 1e9 + 7;
        return (1LL * pow(26, k) * pow(25, n - k)) % MOD;
    }

    int pow(int num, int k) {
        if(k==0) return 1;
        int MOD = 1e9 + 7;

        long long half = pow(num, k/2);

        if(k%2 == 0) {
            return (half * half) % MOD;
        } else {
            return (((half * half) % MOD) * num) % MOD;
        }
    }
};
