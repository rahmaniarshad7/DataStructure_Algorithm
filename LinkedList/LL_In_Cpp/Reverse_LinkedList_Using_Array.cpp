#include<iostream>
#include<bits/stdc++.h>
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
    vector<int> ans;

    public:
    // constructor
    List(){
        head = nullptr;
        temp = nullptr;
    }
    //create node function
    Node *createNode(int value){
        Node *newNode = new Node(value);
        return newNode;
    }
    // append() insert node at end
    void append(int value){
        Node *newNode = createNode(value);
        if(head == nullptr){
            head = newNode;
            temp = head;
        }
        temp ->next = newNode;
        temp = newNode;
    }
    // Reverse Linked list()
    void reverseList(){
        Node *temp = head;
        while(temp){
            ans.push_back(temp ->data);
            temp = temp ->next;
        }
        Node *temp1 = head;
        int i = ans.size() - 1;
        while(temp1){
            temp1 ->data = ans[i];
            i--;
            temp1 = temp1 ->next;
        }
    }
    // PrintList() 
    void printList(){
        Node *temp = head;
        while(temp){
            cout<<temp ->data <<" -> ";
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

    for(int i = 0; i < n; i++){
        cout<<"Enter Data : ";
        cin>>value;
        list.append(value);
    }
    cout<<endl;
    cout<<"Original List ";
    list.printList();

    cout<<endl;
    cout<<"Reverse List : ";
    list.reverseList();
    list.printList();
    return 0;
    
}