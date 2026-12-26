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
    void delete_at_begain(){
        if(head == nullptr){
            cout<<"Empty List : ";
            return;
        }
        Node *temp;
        if(head ->next == nullptr){
            temp = head;
            head = nullptr;
            tail = nullptr;
            delete temp;
        }
        else{
            temp = head;
            head = head ->next;
            head ->prev = nullptr;
            delete temp;
        }
    }

        void delete_at_end(){
        if(head == nullptr){
            cout<<"Empty List : ";
            return;
        }
        Node *temp;
        // Single Node
        if(head ->next == nullptr){
            temp = head;
            head = nullptr;
            tail = nullptr;
            delete temp;
        }
        else{
            temp = tail;
            tail = tail ->prev;
            tail ->next = nullptr;
            delete temp;
        }
    }


void delete_at_position(int position) {

    if(head == nullptr) {
        cout << "Empty List : ";
        return;
    }

    Node *curr = head;
    Node *prev = nullptr;
    Node *temp = head;

    int count = 0;

    while(temp) {
        count++;
        temp = temp->next;
    }

    if(position < 0 || position >= count) {
        cout << "Invalid Position : ";
        return;
    }
    else if(position == 0) {
        delete_at_begain();
    }
    else if(position == count - 1) {
        delete_at_end();
    }
    else {
        for(int i = 0; i < position; i++) {
            prev = curr;
            curr = curr->next;
        }

        temp = curr;

        prev->next = temp->next;
        temp->next->prev = prev;

        delete temp;
    }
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
    cout<<"Before deteion : ";
    list.forwardPrint();

    int pos;
    cout<<"\nEnter Postion to delete : ";
    cin>>pos;

    list.delete_at_position(pos);
    cout<<"\nAfter deletion : ";
    list.forwardPrint();

    return 0;
}