#include <stdio.h>
#include <stdlib.h>

typedef struct HashTab{
    int key;
    int mark;

}htab;


void insert(htab *ht, int sz , int key, int* count){
    int value;
    if(sz==(*count)){
        printf("Table is full");
    }
    else{
        int index = key%value;
        while(ht[index].mark == 1){
            index = (index+1)%sz;
        }
        ht[index].key = key;
        ht[index].mark = 1;
        (*count)++;
    }
}

int main(){
    htab *ht;
    int size,ch,key,count;
    ht = (htab*)malloc(sizeof(htab));
    printf("Enter the size of the hash table: ");
    scanf("%d",&size);
    for(int i=0;i<size;i++){
        ht[i].mark = 0;
        count = 0;
        do{
            printf("1. Insert 2. Display");
            printf("Enter your choice");
            scanf("%d",&ch);
            switch(ch)
            {
                case 1:
                    printf("ENter the Key");
                    scanf("%d",&key);
                    insert(ht,size,key,count);

            }
        }while();
    }
}