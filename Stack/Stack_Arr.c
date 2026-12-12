#include<stdio.h>
#define MAX 5
int stack[MAX];
int top = -1;

void push(int value){
    if(top == MAX -1){
        printf("Overflow : ");
        return;
    }
    top++;
    stack[top] = value;
    printf("Element push successfully : ");
}

void pop(){
    if(top == -1){
        printf("Stack is Underflow : ");
        return;
    }
    printf("\nElement removed : ");
    top--;
}

void peek(){
    if(top == -1){
        printf("\nStack is empty : ");
        return;
    }
    printf("\n%d top element : ", stack[top]);
}

void display(){
    int i;
    for(i = top; i >= 0; i--){
        printf("%d ", stack[i]);
    }
}

int main(){
    int n = MAX;
    for(int i = 0; i < n; i++){
        int value;
    printf("\nEnter Value : ");
    scanf("%d", &value);
    push(value);
    }
    pop();
    peek();
    display();

    return 0;
}
