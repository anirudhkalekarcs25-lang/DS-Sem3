
#include <stdio.h>
#define MAX 7


void bfs(int adj[][MAX], int n, int start)
{
    int queue[MAX], front = 0, rear = -1;
    int visited[MAX] = {0};
    int v, i;

    queue[++rear] = start;
    visited[start] = 1;

    while (front <= rear) {
        v = queue[front++];
        printf("%d ", v);
        for (i = 0; i < n; i++)
            if (adj[v][i] && !visited[i]) {
                queue[++rear] = i;
                visited[i] = 1;
            }
    }
}




int main(void)
{
    int adj[MAX][MAX] = {

        {0,1,0,1,0,0,0},
        {1,0,1,1,0,1,1},
        {0,1,0,1,1,1,0},
        {1,1,1,0,1,0,0},
        {0,0,1,1,0,0,1},
        {0,1,1,0,0,0,0},
        {0,1,0,0,1,0,0}
    };

    printf("BFS from 0: ");
    bfs(adj, MAX, 0);
   
    return 0;
}
