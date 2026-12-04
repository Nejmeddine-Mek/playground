#include "./bruteForce.hpp"


int solveBruteForce(size_t n, vector<vector<int>>& dist){
    
    vector<int> cities(n - 1);
    iota(cities.begin(), cities.end(), 1);
    int cost = INF;
    
    auto start = chrono::high_resolution_clock::now();
    do{
        int current_cost = 0;
        int current_city = 0;
        for(int next_city: cities){
            current_cost += dist[current_city][next_city];
            current_city = next_city;
        }
        current_cost += dist[current_city][0];
        cost = min(current_cost, cost);
    }while(next_permutation(cities.begin(), cities.end()));
    auto end = chrono::high_resolution_clock::now();
    auto elapsed_time = chrono::duration_cast<chrono::nanoseconds>(end - start);

    cout << "Duration to solve the salesman problem with " << n << " nodes, using the brute force method takes: " << elapsed_time.count() << " ns\n";


    return cost;
}
