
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

    // Insertion at End
    void insertAtEnd(int value) {

        Node *newNode = createNode(value);

        // If list is empty
        if(head == nullptr) {
            head = newNode;
            return;
        }

        // Traverse the list
        Node *temp = head;

        while(temp->next != nullptr) {
            temp = temp->next;
        }

        // Connect new node
        temp->next = newNode;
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

    int n, value;

    cout << "Enter Number of Nodes: ";
    cin >> n;

    for(int i = 1; i <= n; i++) {

        cout << "Enter Data: ";
        cin >> value;

        list.insertAtEnd(value);
    }

    cout << "\nLinked List: ";
    list.display();

    // Insert another node at end
    list.insertAtEnd(60);

    cout << "After Insertion at End: ";
    list.display();

    return 0;
}
