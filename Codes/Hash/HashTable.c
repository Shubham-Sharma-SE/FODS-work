#include<stdio.h>
#define HashSize 101

int isvalid(char input[], int *number){ 
    int i=0;
    int sign=1;
    int value=0;

    if(input[i]=='-'){
        sign=-1;
        i++;
    }

    if(input[i]=='\n' || input[i]=='\0'){
        return 0;
    }

    while(input[i]!='\n' && input[i]!='\0'){
        if(input[i]<'0' || input[i]>'9'){
            return 0;
        }

        value=value*10+(input[i]-'0');
        i++;
    }

    *number=sign*value;
    return 1;
}

int readInteger(char message[]){
    char input[100];
    int number;

    while(1){
        printf("%s",message);

        if(fgets(input,sizeof(input),stdin)==NULL){
            printf("Input error. Please try again.\n");
            continue;
        }

        if(isvalid(input,&number)){
            return number;
        }

        printf("Invalid input. Enter one integer only.\n");
    }
}

struct HashMap{
    int key;
    int value;
    int occupied;
};

struct HashMap table[HashSize];

int hashfunc(int key){
    return ((key % HashSize) + HashSize) % HashSize; 
}

void insert(int key, int value){
    int index;
    int hashindex = hashfunc(key);
    int deletedindex = -1;

    for(int i=0;i<HashSize;i++){
        index = (hashindex + i*i) % HashSize;

        if(table[index].occupied==1){
            if(table[index].key==key){
                table[index].value=value;
                printf("Value Inserted Successfully\n");
                return;
            }
        }
        else if(table[index].occupied==2){
            if(deletedindex==-1){
                deletedindex=index;
            }
        }
        else{
            if(deletedindex!=-1){
                index=deletedindex;
            }

            table[index].key=key;
            table[index].value=value;
            table[index].occupied=1;

            printf("Inserted Successfully at index %d\n",index);
            return;
        }
    }

    if(deletedindex!=-1){
        table[deletedindex].key=key;
        table[deletedindex].value=value;
        table[deletedindex].occupied=1;

        printf("Inserted Successfully at index %d\n",deletedindex);
    }
    else{
        printf("No available location in probing sequence\n");
    }
}

void search(int key){
    int index;
    int hashindex=hashfunc(key);
    int i;

    for(i=0;i<HashSize;i++){
        index=(hashindex+i*i)%HashSize;

        if(table[index].occupied==0){
            printf("Key not found\n");
            return;
        }

        if(table[index].occupied==1 && table[index].key==key){
            printf("Key Found!\n");
            printf("Index = %d\n",index);
            printf("Value = %d\n",table[index].value);
            return;
        }
    }

    printf("Key not found\n");
}

void delete(int key){
    int index;
    int hashindex=hashfunc(key);
    int i;

    for(i=0;i<HashSize;i++){
        index=(hashindex+i*i)%HashSize;

        if(table[index].occupied==0){
            printf("Key not found\n");
            return;
        }

        if(table[index].occupied==1 && table[index].key==key){
            table[index].occupied=2;
            printf("Key Deleted Successfully\n");
            return;
        }
    }

    printf("Key not found\n");
}

void update(int key, int value){
    int index;
    int hashindex=hashfunc(key);
    int i;

    for(i=0;i<HashSize;i++){
        index=(hashindex+i*i)%HashSize;

        if(table[index].occupied==0){
            printf("Key not found\n");
            return;
        }

        if(table[index].occupied==1 && table[index].key==key){
            table[index].value=value;
            printf("Value Updated Successfully\n");
            return;
        }
    }

    printf("Key not found\n");
}

void display(){
    int i;

    for(i=0;i<HashSize;i++){
        if(table[i].occupied==1){
            printf("Index = %d, Key = %d, Value = %d\n",
                   i,table[i].key,table[i].value);
        }
        else if(table[i].occupied==2){
            printf("Index = %d is Deleted\n",i);
        }
        else{
            printf("Index = %d is Empty\n",i);
        }
    }
}

int main(){
    int choice;
    int n1,n2;

    do{
        printf("\n== Enter Your Choice ==\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Update\n");
        printf("5. Display\n");
        printf("6. Exit\n");

        choice=readInteger("Enter choice: ");

        switch(choice){

            case 1:
                n1=readInteger("Enter the key to insert: ");
                n2=readInteger("Enter the value to insert: ");

                insert(n1,n2);
                break;

            case 2:
                n1=readInteger("Enter the key to search: ");

                search(n1);
                break;

            case 3:
                n1=readInteger("Enter the key to delete: ");

                delete(n1);
                break;

            case 4:
                n1=readInteger("Enter the key to update: ");
                n2=readInteger("Enter the new value: ");

                update(n1,n2);
                break;

            case 5:
                display();
                break;

            case 6:
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    }while(choice!=6);

    return 0;
}