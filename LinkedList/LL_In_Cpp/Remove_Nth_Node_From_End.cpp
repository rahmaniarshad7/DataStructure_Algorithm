#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node *next;

    Node(int value){
        data = value;
        next = nullptr;
    }
};
class List{
    private:
    Node *head;
    Node *temp;

    public:
    List(){
        head = nullptr;
        temp = nullptr;
    }
    Node *createNode(int value){
        Node *newNode = new Node(value);
        return newNode;
    }
    void append(int value){
        Node *newNode = createNode(value);
        if(head == nullptr){
            head = newNode;
            temp = head;
        }
        temp ->next = newNode;
        temp = newNode;
    }
    void display(){
        temp = head;
        while(temp){
            cout<<temp ->data<<" -> ";
            temp = temp ->next;
        }
        cout<<"nullptr";
    }
};
int main(){
    List list;
    int n, value;
    cout<<"Enter Number of Nodes : ";
    cin>>n;
    for(int i = 1; i<= n; i++){
        cout<<"Enter Data : ";
        cin>>value;
        list.append(value);
    }
    list.display();

    return 0;
}