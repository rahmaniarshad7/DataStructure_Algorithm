
#include <iostream>
using namespace std;

class List {

private:

    struct Node {
        int data;
        Node *next;
    };

    Node *head = nullptr;

public:

    // Create New Node
    Node* createNode(int value) {

        Node *newNode = new Node;

        newNode->data = value;
        newNode->next = nullptr;

        return newNode;
    }

    // Insert at End
    void insertAtEnd(int value) {

        Node *newNode = createNode(value);

        if(head == nullptr) {
            head = newNode;
            return;
        }

        Node *temp = head;

        while(temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    // Insert at Specific Position
    void insertAtPosition(int value, int position) {

        Node *newNode = createNode(value);

        // Position 1
        if(position == 1) {

            newNode->next = head;
            head = newNode;

            return;
        }

        Node *temp = head;

        // Reach previous node
        for(int i = 1; i < position - 1; i++) {

            if(temp == nullptr) {
                cout << "Invalid Position!" << endl;
                delete newNode;
                return;
            }

            temp = temp->next;
        }

        // Check invalid position
        if(temp == nullptr) {
            cout << "Invalid Position!" << endl;
            delete newNode;
            return;
        }

        // Connect new node
        newNode->next = temp->next;

        temp->next = newNode;

        cout << "Node Inserted Successfully!" << endl;
    }

    // Display Linked List
    void display() {

        Node *temp = head;

        while(temp != nullptr) {

            cout << temp->data << " -> ";

            temp = temp->next;
        }

        cout << "nullptr" << endl;
    }

    // Destructor
    ~List() {

        Node *temp;

        while(head != nullptr) {

            temp = head;
            head = head->next;

            delete temp;
        }
    }
};

int main() {

    List list;

    int n, value, position;

    cout << "Enter Number of Nodes: ";
    cin >> n;

    for(int i = 1; i <= n; i++) {

        cout << "Enter Data: ";
        cin >> value;

        list.insertAtEnd(value);
    }

    cout << "\nOriginal Linked List: ";
    list.display();

    cout << "\nEnter Value to Insert: ";
    cin >> value;

    cout << "Enter Position: ";
    cin >> position;

    list.insertAtPosition(value, position);

    cout << "\nUpdated Linked List: ";
    list.display();

    return 0;
}
