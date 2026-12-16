#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *next;

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

class List {
private:
    Node *head;

public:
    List() {
        head = nullptr;
    }

    void append(int value) {
        Node *newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node *curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
    }

    void Delete_Nth_Node_From_End(int n) {
        int count = 0;
        Node *curr = head;
        while (curr != nullptr) {
            count++;
            curr = curr->next;
        }

        if (n <= 0 || n > count || head == nullptr) {
            cout << "Invalid position n.\n";
            return;
        }

        int position = count - n;

        if (position == 0) {
            Node *toDelete = head;
            head = head->next;
            delete toDelete;
            return;
        }

        Node *prev = nullptr;
        curr = head;
        for (int i = 0; i < position; i++) {
            prev = curr;
            curr = curr->next;
        }

        prev->next = curr->next;
        delete curr;
    }

    void display() {
        Node *curr = head;
        while (curr != nullptr) {
            cout << curr->data << " -> ";
            curr = curr->next;
        }
        cout << "nullptr\n";
    }
};

int main() {
    List list;
    int numNodes, value, nFromEnd;

    cout << "Enter Number of Nodes : ";
    cin >> numNodes;

    for (int i = 1; i <= numNodes; i++) {
        cout << "Enter Data : ";
        cin >> value;
        list.append(value);
    }

    cout << "Enter N (position from end to delete) : ";
    cin >> nFromEnd;

    cout << "Before delete :\n";
    list.display();

    list.Delete_Nth_Node_From_End(nFromEnd);

    cout << "After deletion :\n";
    list.display();

    return 0;
}