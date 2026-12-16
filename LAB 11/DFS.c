

#include <stdio.h>
#define MAX 7
void dfs(int adj[][MAX], int n, int start)
{
    int stack[MAX], top = -1,count=0;
    int visited[MAX] = {0};
    int v, i;

    stack[++top] = start;
    visited[start] = 1;
    printf("%d ", start);

    while (top != -1) {
        v = stack[top];
        for (i = 0; i < n; i++)
            if (adj[v][i] && !visited[i]) break;
        if (i < n) {
            visited[i] = 1;
            printf("%d ", i);
            stack[++top] = i;
        } else
            top--;
    }
     for(i=0;i<n;i++)
    {
       if(visited[i]==1){
          count++;
       }


    }
    if(count==n){
        printf("\nCONNECTED Graph!\n");
    }
    else{
       printf("\nNOT CONNECTED Graph!\n");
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


    printf("\nDFS from 0: ");
    dfs(adj, MAX, 0);

    return 0;
}
