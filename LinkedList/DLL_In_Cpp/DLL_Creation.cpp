#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node *prev;
    Node *next;

    Node(int value){
        data = value;
        prev = nullptr;
        next = nullptr;
    }
};
class List{
    private:
    Node *head = nullptr;
    Node *tail = nullptr;

    public:
    Node *createNode(int value){
        Node *newNode = new Node(value);
        return newNode;
    }
    void append(int value){
        Node *newNode = createNode(value);
        if(head == nullptr){
            head = newNode;
            tail = newNode;
        }
        else{
            tail ->next = newNode;
            newNode ->prev = tail;
            tail = newNode;
        }
    }
    void forwardPrint(){
        Node *temp = head;
        while(temp){
            cout<<temp ->data <<" -> ";
            temp = temp ->next;
        }
        cout<<"nullptr";
    }
    void backwardPrint(){
        Node *temp = tail;
        while(temp){
            cout<<temp ->data <<" -> ";
            temp = temp ->prev;
        }
        cout<<"nullptr";
    }
};
int main(){
    List list;
    int n, value;

    cout<<"Number of Nodes : ";
    cin>>n;

    for(int i = 1; i <= n; i++){
        cout<<"Enter Data : ";
        cin>>value;
        list.append(value);
    }
    cout<<"Forward Print : \n";
    list.forwardPrint();

    cout<<"\nBackward print : \n";
    list.backwardPrint();

    return 0;
}











