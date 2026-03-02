#include<iostream>
using namespace std;
# define v 5


void dfs(int node, int graph[v][v], bool visited[v])
{
    visited[node]=true;
    cout<<node<<" ";
    for(int i=0; i<v; i++)
    {
        if(!visited[i] && graph[node][i]==1)
        {
                    dfs(i, graph, visited);
        }
    }    
}

int main()
{
    int graph[v][v]={
        {0,1,1,0,0},
        {0,0,0,1,1},
        {0,0,0,0,0}, 
        {0,0,0,0,0},
        {0,0,0,0,0},
    };
    bool visited[v] = {false};
    dfs(0,graph,visited);
    return 0;
}