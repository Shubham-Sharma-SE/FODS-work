#include <stdio.h>
#include <stdlib.h>
#define size 5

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

void insertionSort(int arr[],int n){
    int i,j,key;

    for(i=1;i<n;i++){
        key=arr[i];
        j=i-1;

        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }

        arr[j+1]=key;
    }
}

void BubbleSort(int arr[],int n){
    for(int i=0;i<n;i++){
        int swapped=0;

        for(int j=0;j<n-i-1;j++){
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
                swapped=1;
            }
        }

        if(swapped==0){
            break;
        }
    }
}

void selectionSort(int arr[],int n){
    int min;

    for(int i=0;i<n-1;i++){
        min=i;

        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[min]){
                min=j;
            }
        }

        int temp=arr[min];
        arr[min]=arr[i];
        arr[i]=temp;
    }
}

/* Merge Sort */
void merge(int arr[],int start,int mid,int end){
    int i=start;
    int j=mid+1;
    int k=0;
    int temp[100];

    while(i<=mid && j<=end){
        if(arr[i]<=arr[j]){
            temp[k]=arr[i];
            i++;
        }
        else{
            temp[k]=arr[j];
            j++;
        }
        k++;
    }

    while(i<=mid){
        temp[k]=arr[i];
        i++;
        k++;
    }

    while(j<=end){
        temp[k]=arr[j];
        j++;
        k++;
    }

    for(int idx=0;idx<k;idx++){
        arr[start+idx]=temp[idx];
    }
}

void mergesort(int arr[],int start,int end){
    if(start>=end){
        return;
    }

    int mid=start+(end-start)/2;

    mergesort(arr,start,mid);
    mergesort(arr,mid+1,end);

    merge(arr,start,mid,end);
}

/* Quick Sort */
int partition(int arr[],int low,int high){
    int pivot=arr[high],temp;
    int i=low-1;

    for(int j=low;j<high;j++){
        if(arr[j]<pivot){
            i++;

            temp=arr[i];
            arr[i]=arr[j];
            arr[j]=temp;
        }
    }

    temp=arr[i+1];
    arr[i+1]=arr[high];
    arr[high]=temp;

    return i+1;
}

void QuickSort(int arr[],int low,int high){
    if(low<high){
        int p=partition(arr,low,high);

        QuickSort(arr,low,p-1);
        QuickSort(arr,p+1,high);
    }
}

int main(){
    int arr[size];
    int input;
    int n=sizeof(arr)/sizeof(arr[0]);
    int left=0;
    int right=n-1;
    int choice;

    for(int i=0;i<n;i++){
        input=readInteger("Enter a number: ");
        arr[i]=input;
    }

    do{
        choice=readInteger(
            "\n==Sorting menu==\n"
            "1. Bubble Sort\n"
            "2. Insertion Sort\n"
            "3. Selection Sort\n"
            "4. Merge Sort\n"
            "5. Quick Sort\n"
            "6. Exit\n"
            "Enter choice: "
        );

        if(choice<1 || choice>6){
            printf("Invalid choice. Enter a number from 1 to 6.\n");
        }

    }while(choice<1 || choice>6);

    switch(choice){
        case 1:
            BubbleSort(arr,n);
            break;

        case 2:
            insertionSort(arr,n);
            break;

        case 3:
            selectionSort(arr,n);
            break;

        case 4:
            mergesort(arr,left,right);
            break;

        case 5:
            QuickSort(arr,left,right);
            break;

        case 6:
            printf("Exiting the program...\n");
            return 0;
    }

    printf("Sorted result: ");

    for(int k=0;k<n;k++){
        printf("%d ",arr[k]);
    }

    printf("\n");

    return 0;
}