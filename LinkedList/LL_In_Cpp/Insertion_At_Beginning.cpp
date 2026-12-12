#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node *next;
};

class LinkedList{
    private:
    Node *head;
    Node *temp;

    public:
    LinkedList(){
        head = nullptr;
        temp = nullptr;
    }
    Node *createNode(int value){
        Node *newNode = new Node();
        if(newNode == NULL){
            cout<<"Memory not allocated : ";
            exit(EXIT_FAILURE);
        }
        newNode ->data = value;
        newNode ->next = nullptr;
        return newNode;
    }

    void append(int value){
        Node *newNode = createNode(value);
        if(head == nullptr){
            head = newNode;
            temp = head;
            return;
        }
        temp ->next = newNode;
        temp = newNode;
    }
    void Insert_At_Beginning(int value){
        Node *newNode = createNode(value);
        newNode ->next = head;
        head = newNode;
    }
    void printNode(){
        Node *temp = head;
        while(temp != nullptr){
            cout<<temp ->data<<" ";
            temp = temp ->next;
        }
        cout<<"nullptr";
    }
};
int main(){
    LinkedList list;
    int n, value;

    cout<<"Enter Number of Node : ";
    cin>>n;

    for(int i = 1; i <= n; i++){
        cout<<"Enter Data : ";
        cin>>value;
        list.append(value);
    }

    int data;
    cout<<"\nEnter data to insert : ";
    cin>>data;

    cout<<"Befor Insert Data : ";
    list.printNode();
    list.Insert_At_Beginning(data);

    cout<<"\nAfter Insert data : ";
    list.printNode();

    return 0;
}
