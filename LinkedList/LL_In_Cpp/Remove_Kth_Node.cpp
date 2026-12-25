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
    Node *head = nullptr;
    Node *temp = nullptr;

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
        temp ->next = newNode;
        temp = newNode;
    }
    void display(){
        Node *temp = head;
        while(temp){
            cout<<temp ->data <<" -> ";
            temp = temp ->next;
        }
        cout<<"nullptr";
    }
    void remove_Kth_Element(int k){
        if(k == 1){
            head = nullptr;
            return;
        }
        Node *current = head;
        Node *prev = nullptr;
        int count = 1;
        while(current){
            if(k == count){
                prev ->next = current ->next;
                delete current;
                current = prev ->next;
                count = 1;
            }
            else{
                prev = current;
                current = current ->next;
                count++;
            }
        }
    }
};
int main(){
    List list;
    int n, value;

    cout<<"Enter Number of Nodes : ";
    cin>>n;
    for(int i = 1; i <= n; i++){
        cout<<"Enter Data : ";
        cin>>value;
        list.append(value);
    }
    int k;
    cout<<"Enter Kth Position ;to delete Node : ";
    cin>>k;

    list.remove_Kth_Element(k);
    list.display();

    return 0;
}
