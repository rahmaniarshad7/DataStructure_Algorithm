
#include <iostream>
using namespace std;

class List {

private:

    struct Node {
        int data;
        Node* next;
    };

    Node* head = nullptr;

public:

    // Create New Node
    Node* createNode(int value) {

        Node* newNode = new Node;

        newNode->data = value;
        newNode->next = nullptr;

        return newNode;
    }

    // Insert Node at End
    void insertAtEnd(int value) {

        Node* newNode = createNode(value);

        if(head == nullptr) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while(temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newNode;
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

int main() {

    List list;

    // Creating 5 Nodes
    list.insertAtEnd(1);
    list.insertAtEnd(2);
    list.insertAtEnd(3);
    list.insertAtEnd(4);
    list.insertAtEnd(5);

    // Display Linked List
    cout << "Singly Linked List:" << endl;

    list.display();

    return 0;
}
