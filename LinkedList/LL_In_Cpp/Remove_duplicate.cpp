#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node *next = nullptr;

    Node(int value){
        data = value;
        next = nullptr;
    }
};
class List{
    private:
    Node *head = nullptr, *temp = nullptr;

    public:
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
        else{
            temp ->next = newNode;
            temp = newNode;
        }
    }
    void removeDuplicate(){
        if(head == nullptr || head ->next == nullptr){
            return;
        }
        Node *current = head;
        Node *front = current ->next;
        while(current != nullptr && front != nullptr){
            if(current ->data == front ->data){
                current ->next = front ->next;
                delete front;
                front = current ->next;
            }
            else{
                current = current ->next;
                front = front ->next;
            }
        }
    }
    void display(){
        Node *temp = head;
        while(temp != nullptr){
            cout<<temp ->data <<" -> ";
            temp = temp ->next;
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
    cout<<"Befor Removing duplicate : "<<endl;
    list.display();

    cout<<"\nAfter Removing duplicate : \n";
    list.removeDuplicate();
    list.display();

    return 0;
}