#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node* link;
    
}node;

node(*a[10]);


void insert(int i,int j){
    node *tmp = (node*)malloc(sizeof(node));
    tmp->data = j;
    tmp->link = a[i];
    a[i] = tmp;

}

void creategraph(int n){
    
    for(int i = 1;i<n;i++){
        a[i] = NULL;
    }
    int i,j;
    while(1){
        printf("Enter i and j");
        scanf("%d%d",&i,&j);
        if(i==0 && j==0){
            break;
        }
        insert(i,j); 

    }

}

void BFS(int src){
    int visited[10];
    visited[src] = 1;
    printf("%d",src);
    node *p;
    for(p = a[src];p!=NULL;p=p->link){
        int w = p->data;
    
    if(visited[w]==0) BFS(w);
    }
}
