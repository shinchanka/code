#include<iostream>
using namespace std;
# define v 5

void bfs(int start, int graph[v][v])
{
    bool visited[v]={false};
    int qu[v];
    int f=0;
    int r=0;
    
    r++;
    while(f<r)
    {
        int node = qu[f];
        f++;
        cout<<node<<" ";
        for(int i=0; i<v; i++)
        {
            if(!visited[i] && graph[node][i]==1)
            {
                visited[i]=true;
                qu[r]=i;
                r++;
            }
        }
    }
}








int main(){
    int graph[v][v]={
        {0,1,1,0,0},
        {0,0,0,1,1},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0},
    };
    bfs(0, graph);
}