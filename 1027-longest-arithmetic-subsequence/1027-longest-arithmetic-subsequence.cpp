/*
In 2D Dynamic Programming (DP), the total number of states is decided by the product of both axes ($Rows \times Columns$). However, whether you combine them into a single number or keep them separate in code depends entirely on the size of the numbers (constraints) and the data structure you choose. [1] 
Here is exactly how it is decided.
------------------------------
## 1. How the Number of States is Decided (The Math)
The total number of unique situations your program can visit is always the product of the two axes.

* If you have a grid with $5$ rows and $10$ columns, the total possible states is $5 \times 10 = 50$.
* If you have a grid where rows go up to $10^9$ and columns go up to $10^9$, the total possible coordinate pairs is $10^9 \times 10^9 = 10^{18}$.

------------------------------
## 2. How Code Handles the Axes (The Decision Tree)
You decide how to represent these axes based on two rules: Memory Limit and Data Density.
## Scenario A: The Grid is Dense and Small (Vector Way) [2] 

* The Rule: If $Rows \times Columns \le 10^6$, use a standard 2D vector/array.
* How it looks: dp[row][col]
* Are they combined? To you, they look separate. But inside your computer's RAM, memory is just one long flat line. The computer automatically flattens them using the product formula: Index = (row * Total_Columns) + col. You don't have to write this math; the compiler does it for you. [3, 4] 

## Scenario B: The Grid is Huge and Sparse (Map Way)

* The Rule: If $Rows$ or $Columns$ can go up to $10^9$, but your program only actually visits a few thousand states, a 2D vector will crash your program. You must use a Map.
* How they are combined: Because a map only takes one single key, you must manually combine the two axes into one.

------------------------------
## 3. Exactly How to Combine 2 Axes for a Map
If you fall into Scenario B, you decide how to combine them based on the type of map you use:
## Method 1: The Product Formula (For Hash Maps / unordered_map)
You multiply the first axis by a multiplier and add the second axis to create a single, massive, unique integer.

* The Rule: The multiplier must be larger than the maximum possible value of the second axis so the numbers never overlap.
* Formula: Key = (row * (Max_Col_Value + 1)) + col
* Example: If columns can go up to $10^6$, your multiplier can be $10^6 + 1$.
For row = 5 and col = 3:
$\text{Key} = (5 \times 1,000,001) + 3 = 5,000,008$.
This single number is your map key: dp[5000008].

## Method 2: The Object/Pair Bundle (For Tree Maps / std::map)
Instead of doing math, you glue the two numbers together into a single structural bundle.

* How it works: In languages like C++, you use a pair. In Python, you use a tuple (row, col).
* Example: dp[{row, col}] = answer or dp[(row, col)] = answer.
* How it's decided: The map treats this bundle as a single unique key. It decides how to store it by looking at the first number first, and using the second number as a tie-breaker. [5] 

------------------------------
## Summary Checklist

   1. Calculate the Max Row $\times$ Max Col.
   2. Is it $\le 10^6$? Keep them separate in a standard 2D Vector (dp[r][c]).
   3. Is it $> 10^6$? Combine them into a single key using a Pair (for sorted maps) or the Product Formula (for hash maps).

*/

/*
In the map version, you noticed three distinct components:

   1. The vector index (i). -> This replaces the first index of your 2D vector ([i]).
   2. The key inside the map. -> This replaces the second index of your 2D vector ([diff]).
   3. The value inside the map. -> This replaces the actual data or number stored inside the grid cell (dp[i][diff]).

## 🔑 The Key
* What it stores: The common difference (diff).

## 📊 The Value
* What it stores: The length of the arithmetic sequence ending at index i with that specific difference.

*/

class Solution {
// what map handle that vector can't?
// vector works file until key range (max possible value- min possible value) is <=10^6
// maps is used to handle the cases when key range is greater than 10^6
// A vector requires memory for every index up to the maximum key, which causes a memory crash if the range exceeds 10⁶. A map handles cases where the key range is large (up to 10¹⁸), negative, or a string because it only allocates memory for the keys you actually insert.

// here using map instead of vector is beneficial because using vector we are using till 1001, where mostly are sparse and not needed.
public:
    int longestArithSeqLength(vector<int>& nums) {
        int n= nums.size();
        vector<unordered_map<int, int>> dp(n);

        int maxlen=2;
        for(int i=0;i<n;++i) {
            for(int j=0;j<i;++j) {
                int diff= nums[i]- nums[j];
                if(dp[j].count(diff)) {
                    dp[i][diff] = dp[j][diff]+1;
                } else {
                    dp[i][diff]=2;
                }

                maxlen= max(maxlen, dp[i][diff]);
            }
        }

        return maxlen;
    }
};


/*
LOGIC DOCUMENTATION:-
arithmetic sequence is defined by same difference between i,j
therefore we have 3 variable: i, diff, j (i-> )
we can also optimize to any 2 from these 3.

1. dp[i][j] -> length of longest arithmetic subsequence, ending at index i with j difference.
T= O(10^6), S= O(10^6);
difference can also be negative

or, 

2. dp[i][j] -> i indicates new element of sequence, j indicates last element of sequence

new element of sequence for each last element 
or, last element for each new element

*/

/*
MISTAKES:-
⚠️ The Myth: The "Loop Match" RuleThe Myth: Your loops must always iterate through the exact dimensions used to define your dp table. If the table is dp[i][diff], you must write a loop for i and a loop for diff.
The Reality: We loop through i and j (two array elements) instead of diff.
Main Point: In this problem, index pairs determine the state variables. We loop through the elements (i and j) to discover the keys (diff), rather than looping through the keys directly.
*/

// class Solution {
// // ATTEMPT 1
// public:
//     int longestArithSeqLength(vector<int>& nums) {
//         int n= nums.size();
//         if(n<=2) return n;
//         vector<vector<int>> dp(n, vector<int>(1001, 1)); // dp[i][diff], i-> subsequence ending at index i, j-> difference possible from the index before i
//         int offset= 500;
//         int maxLength=0;

//         for(int i=0;i<n;++i) { // new element of subsequence
//             for(int j=0;j<i;++j) { // last element of subsequence
//                 int diff= nums[i]-nums[j]+offset;

//                 dp[i][diff]= dp[j][diff]+1;

//                 maxLength= max(maxLength, dp[i][diff]);
//             }
//         }

//         return maxLength;
//     }
// };


/*
🐢 Map: Better Space Optimization
Space: It only uses memory when a specific difference is actually found. It avoids wasting memory on empty columns.
Speed: It is slower. Every time you write dp[j][diff], the computer has to run a mathematical calculation (a hash function) to find where that key is stored.
🏁 Vector: Better Speed Optimization
Speed:It is ultra-fast. The computer knows exactly where every row and column is in memory, so it can jump directly to dp[i][diff] without doing any complex math
Space: It is worse for space. It creates a massive grid (n * 1001) right away. Even if a difference never appears in the array, the space for it is still allocated.
*/