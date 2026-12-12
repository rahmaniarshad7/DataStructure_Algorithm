#define SIZE 6
#include<stdio.h>

int Queue[SIZE];
int front = -1;
int Rear = -1;

void EnQueue(int value){
    //step 1: check overflow
    if(Rear == SIZE - 1){
        printf("Overflow");
        return;
    } 
    //step 2: check empty Queue
    else if(front == -1){
        front = 0;
        Rear = 0;
        Queue[Rear] = value;
    }
    else{
        Rear++;
        Queue[Rear] = value;
    }
}

void DeQueue(){
    
}

void printQueue(){
    for(int i = front; i <= Rear; i++){
        printf("%d ->", Queue[i]);
    }
}
int main(){
    int value;
    for(int i = 1; i <= SIZE; i++){
        printf("Enter Data : ");
        scanf("%d", &value);
        EnQueue(value);
    }
    printQueue();

    return 0;
}
