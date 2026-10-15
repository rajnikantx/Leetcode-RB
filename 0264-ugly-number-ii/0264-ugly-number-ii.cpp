class Solution {
public:
    int nthUglyNumber(int n) {
        // Changed int to long long to prevent integer overflow
        priority_queue<long long, vector<long long>, greater<long long>> pq;
        pq.push(1);

        unordered_set<long long> unique;
        unique.insert(1);

        vector<int> selectedPrime = {2, 3, 5};
        long long currUgly = 1; // Changed to long long

        for(int i = 0; i < n; ++i) {
            currUgly = pq.top();
            pq.pop();

            for(int prime : selectedPrime) {
                long long nextUgly = currUgly * prime; // Multiplication uses long long
                if(!unique.count(nextUgly)) {
                    pq.push(nextUgly);
                    unique.insert(nextUgly);
                }
            }
        }

        return static_cast<int>(currUgly); // Cast back to int when returning
    }
};