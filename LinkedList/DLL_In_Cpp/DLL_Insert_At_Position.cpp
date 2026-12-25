
#include<iostream>
using namespace std;

class Node {
public:
    int data;
    Node *prev;
    Node *next;

    Node(int value) {
        data = value;
        prev = nullptr;
        next = nullptr;
    }
};

class List {
private:
    Node *head = nullptr;
    Node *tail = nullptr;

public:

    // Create Node
    Node* createNode(int value) {
        Node *newNode = new Node(value);
        return newNode;
    }

    // Insert at End
    void append(int value) {
        Node *newNode = createNode(value);

        if(head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // Insert at Beginning
    void insert_At_Begin(int value) {
        Node *newNode = createNode(value);

        if(head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    // Insert at End
    void insert_At_End(int value) {
        append(value);
    }

    // Insert at Specific Position (1-based)
    void insert_At_Specific_Position(int value, int position) {

        Node *temp = head;
        int count = 0;

        // Count total nodes
        while(temp != nullptr) {
            count++;
            temp = temp->next;
        }

        // Invalid position
        if(position < 1 || position > count + 1) {
            cout << "Invalid Position!" << endl;
            return;
        }

        // Insert at Beginning
        if(position == 1) {
            insert_At_Begin(value);
            return;
        }

        // Insert at End
        if(position == count + 1) {
            insert_At_End(value);
            return;
        }

        // Insert in Middle
        temp = head;

        for(int i = 1; i < position; i++) {
            temp = temp->next;
        }

        Node *newNode = createNode(value);

        newNode->prev = temp->prev;
        newNode->next = temp;

        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    // Forward Traversal
    void forwardPrint() {
        Node *temp = head;

        while(temp != nullptr) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }

        cout << "nullptr" << endl;
    }

    // Backward Traversal
    void backwardPrint() {
        Node *temp = tail;

        while(temp != nullptr) {
            cout << temp->data << " <-> ";
            temp = temp->prev;
        }

        cout << "nullptr" << endl;
    }
};

int main() {

    List list;

    int n, value;

    cout << "Number of Nodes: ";
    cin >> n;

    for(int i = 1; i <= n; i++) {
        cout << "Enter Data: ";
        cin >> value;
        list.append(value);
    }

    int data, pos;

    cout << "Enter data to insert: ";
    cin >> data;

    cout << "Enter Position to Insert: ";
    cin >> pos;

    cout << "\nBefore Insertion: ";
    list.forwardPrint();

    list.insert_At_Specific_Position(data, pos);

    cout << "\nAfter Insertion: ";
    list.forwardPrint();

    cout << "\nBackward Traversal: ";
    list.backwardPrint();

    return 0;
}
