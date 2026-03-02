#include <iostream>
#include <iomanip>
using namespace std;

#define MAX 20
#define INF 9999

int main() {
    int n;
    cout << "Enter number of cities: ";
    cin >> n;

    string cities[MAX];
    int graph[MAX][MAX];

    // Input city names
    cout << "Enter city names:\n";
    for(int i = 0; i < n; i++) {
        cin >> cities[i];
    }

    // Initialize graph
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(i == j)
                graph[i][j] = 0;
            else
                graph[i][j] = INF;
        }
    }

    int edges;
    cout << "Enter number of routes: ";
    cin >> edges;

    cout << "Enter routes (city1 city2 distance):\n";
    for(int i = 0; i < edges; i++) {
        string c1, c2;
        int dist;
        cin >> c1 >> c2 >> dist;

        int u = -1, v = -1;

        for(int j = 0; j < n; j++) {
            if(cities[j] == c1) u = j;
            if(cities[j] == c2) v = j;
        }

        graph[u][v] = dist;
        graph[v][u] = dist; // Undirected
    }

    // Display Adjacency Matrix
    cout << "\nTransportation Network (Adjacency Matrix):\n";
    cout << setw(10) << "";
    for(int i = 0; i < n; i++)
        cout << setw(10) << cities[i];
    cout << endl;

    for(int i = 0; i < n; i++) {
        cout << setw(10) << cities[i];
        for(int j = 0; j < n; j++) {
            if(graph[i][j] == INF)
                cout << setw(10) << "-";
            else
                cout << setw(10) << graph[i][j];
        }
        cout << endl;
    }

    // Prim’s Algorithm
    int selected[MAX] = {0};
    int no_edge = 0;
    selected[0] = 1;

    cout << "\nMinimum Spanning Tree:\n";
    int total_cost = 0;

    while(no_edge < n - 1) {
        int min = INF;
        int x = 0, y = 0;

        for(int i = 0; i < n; i++) {
            if(selected[i]) {
                for(int j = 0; j < n; j++) {
                    if(!selected[j] && graph[i][j]) {
                        if(min > graph[i][j]) {
                            min = graph[i][j];
                            x = i;
                            y = j;
                        }
                    }
                }
            }
        }

        cout << cities[x] << " - " << cities[y]
             << " : " << graph[x][y] << endl;

        total_cost += graph[x][y];
        selected[y] = 1;
        no_edge++;
    }

    cout << "Total Cost of MST: " << total_cost << endl;

    return 0;
}