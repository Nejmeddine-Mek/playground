#include "./HeldKarp.hpp"

int solveHeldKarp(size_t n, vector<vector<int>>& dist){
    // 1- Get the number of possible subsets
    size_t const subsets = 1 << n;
    
    // 2 - initialize the table where we will be saving previous solutions
    vector<vector<int>> dp(subsets, vector<int>(n,INF));
    auto start = chrono::high_resolution_clock::now();
    dp[1][0] = 0; // const from city 0 to itself is 0
    // 4 - now we work our way through all subsets from size 2 all the way up
    for(int mask = 1; mask < subsets; ++mask){
        if(!(mask & 1)) continue; // meaning if the subset doesn't include the start city, skip

        for(int u = 0; u < n; ++u){
            if(!(mask & (1 << u))) continue; // if u is not in the subset, pass
            
            int prev_mask = mask ^ ( 1 << u);
            if(prev_mask == 0) continue;
            for(int v = 0; v < n; ++v){
                if((prev_mask & (1 << v))){ // if v is in the subset
                    // we assign the min distance to u
                    dp[mask][u] = min(dp[mask][u], dp[prev_mask][v] + dist[v][u]);
                }
            }
        }
    }
    // now we need to go back to city 0
    int min_cost = INF;
    int final_mask = (1 << n) - 1;
    for(int u = 0; u < n; ++u){
        min_cost = min(min_cost, dp[final_mask][u] + dist[u][0]);
    }
    auto end = chrono::high_resolution_clock::now();
    chrono::duration ticks = end - start;
    auto duration_ns = chrono::duration_cast<chrono::nanoseconds>(ticks);

    cout << "Duration to solve the salesman problem with " << n << " nodes, using Held-Karp Algorithm takes: " << duration_ns.count() << " ns\n";
    return min_cost;
}