#include<stdio.h>
#include<stdlib.h>
#define HashSize 100

struct HashMap{
int key;
int value;
int occupied;
};

struct HashMap table[HashSize];

int hashfunc(int key){
    return key%HashSize;
}

void insert(int key, int value){
    int index = hashfunc(key);
    int start = index;
    while(table[index].occupied==1){
        if(table[index].key==key){
            table[index].value = value;
            printf("Value Insertes.\n");
            return;
        }
    }
    index = (index+1)
}