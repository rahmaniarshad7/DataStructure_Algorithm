
#include <iostream>
using namespace std;

// Node Class
class Node {

public:
    int data;
    Node* next;
};


// Linked List Class
class List {

private:
    Node* head;
    Node *temp;

public:

    // Constructor
    List() {
        head = nullptr;
        temp = head;
    }

    // Create New Node
    Node* createNode(int value) {

        Node* newNode = new Node();

        newNode->data = value;
        newNode->next = nullptr;

        return newNode;
    }

    // Append - Insert Node at End
    void append(int value) {

        Node* newNode = createNode(value);

        // If List is Empty
        if(head == nullptr) {
            head = newNode;
            temp = head;
            return;
        }

        temp ->next = newNode;
        temp = newNode;  
    }
    // Delete First Node
    void deletion_at_end(){
        if(head == nullptr){
            cout<<"Emty List : ";
            return;
        }
        else if(head ->next == nullptr){
            delete head;
            head = nullptr;
            temp = nullptr;
            return;
        }
        temp = head;
        while(temp ->next ->next != nullptr){
            temp = temp ->next;
        }
        delete temp ->next;
        temp ->next = nullptr;
        
    }

    // Display Linked List
    void display() {

        Node* temp = head;

        while(temp != nullptr) {

            cout << temp->data << " -> ";

            temp = temp->next;
        }

        cout << "nullptr" << endl;
    }

    // Destructor
    ~List() {

        Node* temp;

        while(head != nullptr) {

            temp = head;
            head = head->next;

            delete temp;
        }
    }
};


// Main Function
int main() {

    List list;

    // Create 5 Nodes
    list.append(1);
    list.append(2);
    list.append(3);
    list.append(4);
    list.append(5);

    // Display Linked List
    cout << "Singly Linked List:" << endl;

    cout<<"Before Deletion : "<<endl;
    list.display();

    cout<<"After Deletion : "<<endl;
    list.deletion_at_end();
    list.display();

    return 0;
}
