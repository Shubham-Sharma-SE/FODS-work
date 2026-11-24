#include <stdio.h>
#define Max 100

int minHeap[Max];
int maxHeap[Max];

int minSize = 0;
int maxSize = 0;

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

int hasHigherPriority(int a, int b, int isMin)
{
    if(isMin == 1)
    {
        return a < b;
    }
    else
    {
        return a > b;
    }
}

void insert(int heap[], int *size, int value, int isMin)
{
    int i;

    if(*size == Max - 1)
    {
        printf("Heap is Full\n");
        return;
    }

    (*size)++;
    i = *size;

    while(i > 1 && hasHigherPriority(value, heap[i/2], isMin))
    {
        heap[i] = heap[i/2];
        i = i/2;
    }

    heap[i] = value;

    printf("Element Inserted Successfully\n");
}

void deleteRoot(int heap[], int *size, int isMin)
{
    int root;
    int last;
    int i;
    int child;

    if(*size == 0)
    {
        printf("Heap is Empty\n");
        return;
    }

    root = heap[1];
    last = heap[*size];

    (*size)--;

    i = 1;

    while(2*i <= *size)
    {
        child = 2*i;

        if(child + 1 <= *size &&
           hasHigherPriority(heap[child+1], heap[child], isMin))
        {
            child = child + 1;
        }

        if(hasHigherPriority(last, heap[child], isMin))
        {
            break;
        }

        heap[i] = heap[child];
        i = child;
    }

    if(*size > 0)
    {
        heap[i] = last;
    }

    printf("Deleted Root Element = %d\n", root);
}

void display(int heap[], int size)
{
    int i;

    if(size == 0)
    {
        printf("Heap is Empty\n");
        return;
    }

    printf("Heap Elements: ");

    for(i = 1; i <= size; i++)
    {
        printf("%d ", heap[i]);
    }

    printf("\n");
}

int main()
{
    int choice;
    int value;

    do
    {
        printf("\n===== HEAP MENU =====\n");
        printf("1. Insert in Min Heap\n");
        printf("2. Delete Root from Min Heap\n");
        printf("3. Display Min Heap\n");
        printf("4. Insert in Max Heap\n");
        printf("5. Delete Root from Max Heap\n");
        printf("6. Display Max Heap\n");
        printf("7. Exit\n");

        choice = readInteger("Enter Your Choice: ");

        switch(choice)
        {
            case 1:
                value = readInteger("Enter Element:");
                insert(minHeap, &minSize, value, 1);
                break;

            case 2:
                deleteRoot(minHeap, &minSize, 1);
                break;

            case 3:
                printf("Min Heap: ");
                display(minHeap, minSize);
                break;

            case 4:
                value = readInteger("Enter Element: ");
                insert(maxHeap, &maxSize, value, 0);
                break;

            case 5:
                deleteRoot(maxHeap, &maxSize, 0);
                break;

            case 6:
                printf("Max Heap: ");
                display(maxHeap, maxSize);
                break;

            case 7:
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    }while(choice != 7);

    return 0;
}

