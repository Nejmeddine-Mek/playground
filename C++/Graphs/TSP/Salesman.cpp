#include "./bruteForce.hpp"
#include "./HeldKarp.hpp"


int main(){
        int n;
    cout << "Enter the number of cities (n): ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of cities." << endl;
        return 1;
    }

    // 1. Initialize an n x n matrix with 0s
    vector<vector<int>> dist(n, vector<int>(n, 0));

    // 2. Set up the random number engine
    random_device rd;  // Seed
    mt19937 gen(rd()); // Mersenne Twister engine
    uniform_int_distribution<> distr(10, 100); // Random numbers between 10 and 100

    // 3. Fill the matrix randomly
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                dist[i][j] = 0; // Distance to self is always 0
            } else {
                dist[i][j] = distr(gen);
            }
        }
    }

    // 4. Print the generated matrix so you can verify the results
    cout << "\nGenerated Distance Matrix:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << dist[i][j] << "\t";
        }
        cout << "\n";
    }
    int min_tsp_brute = solveBruteForce(n,dist);
    cout << "Min TSP: " << min_tsp_brute << endl;

    int min_tsp_held_krap = solveHeldKarp(n, dist);
    cout << "Min TSP: " << min_tsp_held_krap << endl;
    return 0;
}