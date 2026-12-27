
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
using namespace std;

// =====================================
// 1. BOOK NODE CLASS
// =====================================

class BookNode {
public:
    int id;
    string title;
    string author;
    bool available;
    BookNode* next;

    BookNode(int bookId, string bookTitle, string bookAuthor) {
        id = bookId;
        title = bookTitle;
        author = bookAuthor;
        available = true;
        next = nullptr;
    }
};

// =====================================
// 2. RESERVATION QUEUE
// =====================================

class ReservationQueue {
private:
    class RequestNode {
    public:
        int bookId;
        string studentName;
        RequestNode* next;

        RequestNode(int id, string name) {
            bookId = id;
            studentName = name;
            next = nullptr;
        }
    };

    RequestNode* front;
    RequestNode* rear;

public:
    ReservationQueue() {
        front = nullptr;
        rear = nullptr;
    }

    ~ReservationQueue() {
        while (front != nullptr) {
            RequestNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    void enqueue(int id, string name) {
        RequestNode* newNode = new RequestNode(id, name);

        if (rear == nullptr) {
            front = rear = newNode;
            return;
        }

        rear->next = newNode;
        rear = newNode;
    }

    void display() {
        if (front == nullptr) {
            cout << "\nNo reservation requests.\n";
            return;
        }

        RequestNode* temp = front;

        cout << "\n--- Reservation Queue ---\n";

        while (temp != nullptr) {
            cout << "Book ID: " << temp->bookId
                 << " | Student: " << temp->studentName << endl;
            temp = temp->next;
        }
    }

    bool fulfill(int id) {
        RequestNode* temp = front;
        RequestNode* prev = nullptr;

        while (temp != nullptr) {
            if (temp->bookId == id) {
                cout << "\nBook assigned to: "
                     << temp->studentName << endl;

                if (prev == nullptr) {
                    front = temp->next;
                } else {
                    prev->next = temp->next;
                }

                if (temp == rear) {
                    rear = prev;
                }

                delete temp;
                return true;
            }

            prev = temp;
            temp = temp->next;
        }

        return false;
    }
};

// =====================================
// 3. LIBRARY CLASS
// =====================================

class Library {
private:
    BookNode* head;
    ReservationQueue reservations;

    // Search book internally
    BookNode* findBook(int id) {
        BookNode* temp = head;

        while (temp != nullptr) {
            if (temp->id == id) {
                return temp;
            }

            temp = temp->next;
        }

        return nullptr;
    }

public:
    Library() {
        head = nullptr;
        loadFromFile();
    }

    ~Library() {
        BookNode* temp;

        while (head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    // =================================
    // ADD BOOK
    // =================================

    void addBook() {
        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (findBook(id) != nullptr) {
            cout << "Book ID already exists!\n";
            return;
        }

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        BookNode* newNode = new BookNode(id, title, author);

        if (head == nullptr) {
            head = newNode;
        } else {
            BookNode* temp = head;

            while (temp->next != nullptr) {
                temp = temp->next;
            }

            temp->next = newNode;
        }

        saveToFile();

        cout << "\nBook added successfully!\n";
    }

    // =================================
    // DISPLAY ALL BOOKS
    // =================================

    void displayBooks() {
        if (head == nullptr) {
            cout << "\nLibrary is empty!\n";
            return;
        }

        BookNode* temp = head;

        cout << "\n========== BOOK RECORDS ==========\n";

        while (temp != nullptr) {
            cout << "\nBook ID: " << temp->id;
            cout << "\nTitle: " << temp->title;
            cout << "\nAuthor: " << temp->author;
            cout << "\nStatus: "
                 << (temp->available ? "Available" : "Issued");
            cout << "\n--------------------------------\n";

            temp = temp->next;
        }
    }

    // =================================
    // SEARCH BOOK
    // =================================

    void searchBook() {
        int id;

        cout << "\nEnter Book ID to search: ";
        cin >> id;

        BookNode* result = findBook(id);

        if (result == nullptr) {
            cout << "\nBook not found!\n";
            return;
        }

        cout << "\nBook Found!\n";
        cout << "ID: " << result->id << endl;
        cout << "Title: " << result->title << endl;
        cout << "Author: " << result->author << endl;
        cout << "Status: "
             << (result->available ? "Available" : "Issued")
             << endl;
    }

    // =================================
    // DELETE BOOK
    // =================================

    void deleteBook() {
        int id;

        cout << "\nEnter Book ID to delete: ";
        cin >> id;

        if (head == nullptr) {
            cout << "\nLibrary is empty!\n";
            return;
        }

        BookNode* temp = head;
        BookNode* prev = nullptr;

        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "\nBook not found!\n";
            return;
        }

        if (prev == nullptr) {
            head = temp->next;
        } else {
            prev->next = temp->next;
        }

        delete temp;
        saveToFile();

        cout << "\nBook deleted successfully!\n";
    }

    // =================================
    // UPDATE BOOK
    // =================================

    void updateBook() {
        int id;

        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        BookNode* temp = findBook(id);

        if (temp == nullptr) {
            cout << "\nBook not found!\n";
            return;
        }

        cout << "Enter New Title: ";
        getline(cin, temp->title);

        cout << "Enter New Author: ";
        getline(cin, temp->author);

        saveToFile();

        cout << "\nBook updated successfully!\n";
    }

    // =================================
    // SORT BOOKS BY TITLE
    // =================================

    void sortBooks() {
        if (head == nullptr || head->next == nullptr) {
            cout << "\nNot enough books to sort!\n";
            return;
        }

        bool swapped;

        do {
            swapped = false;
            BookNode* temp = head;

            while (temp->next != nullptr) {
                if (temp->title > temp->next->title) {
                    swap(temp->id, temp->next->id);
                    swap(temp->title, temp->next->title);
                    swap(temp->author, temp->next->author);
                    swap(temp->available, temp->next->available);

                    swapped = true;
                }

                temp = temp->next;
            }

        } while (swapped);

        saveToFile();

        cout << "\nBooks sorted alphabetically!\n";
    }

    // =================================
    // ISSUE BOOK
    // =================================

    void issueBook() {
        int id;

        cout << "\nEnter Book ID to issue: ";
        cin >> id;

        BookNode* temp = findBook(id);

        if (temp == nullptr) {
            cout << "\nBook not found!\n";
            return;
        }

        if (!temp->available) {
            cout << "\nBook is already issued!\n";
            cout << "You can reserve it instead.\n";
            return;
        }

        temp->available = false;
        saveToFile();

        cout << "\nBook issued successfully!\n";
    }

    // =================================
    // RETURN BOOK
    // =================================

    void returnBook() {
        int id;

        cout << "\nEnter Book ID to return: ";
        cin >> id;

        BookNode* temp = findBook(id);

        if (temp == nullptr) {
            cout << "\nBook not found!\n";
            return;
        }

        if (temp->available) {
            cout << "\nThis book is not currently issued!\n";
            return;
        }

        temp->available = true;

        if (reservations.fulfill(id)) {
            temp->available = false;
        }

        saveToFile();

        cout << "\nReturn operation completed!\n";
    }

    // =================================
    // RESERVE BOOK
    // =================================

    void reserveBook() {
        int id;
        string name;

        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        BookNode* temp = findBook(id);

        if (temp == nullptr) {
            cout << "\nBook not found!\n";
            return;
        }

        if (temp->available) {
            cout << "\nBook is available. You can issue it directly.\n";
            return;
        }

        cout << "Enter Student Name: ";
        getline(cin, name);

        reservations.enqueue(id, name);

        cout << "\nReservation added to Queue!\n";
    }

    void displayReservations() {
        reservations.display();
    }

    // =================================
    // SAVE BOOKS TO FILE
    // =================================

    void saveToFile() {
        ofstream file("books.txt");

        if (!file) {
            cout << "Error saving file!\n";
            return;
        }

        BookNode* temp = head;

        while (temp != nullptr) {
            file << temp->id << "|"
                 << temp->title << "|"
                 << temp->author << "|"
                 << temp->available << "\n";

            temp = temp->next;
        }

        file.close();
    }

    // =================================
    // LOAD BOOKS FROM FILE
    // =================================

    void loadFromFile() {
        ifstream file("books.txt");

        if (!file) {
            return;
        }

        string line;

        while (getline(file, line)) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos ||
                p2 == string::npos ||
                p3 == string::npos) {
                continue;
            }

            try {
                int id = stoi(line.substr(0, p1));
                string title = line.substr(p1 + 1, p2 - p1 - 1);
                string author = line.substr(p2 + 1, p3 - p2 - 1);
                bool available = stoi(line.substr(p3 + 1)) != 0;

                if (findBook(id) != nullptr) {
                    continue;
                }

                BookNode* newNode = new BookNode(id, title, author);
                newNode->available = available;

                if (head == nullptr) {
                    head = newNode;
                } else {
                    BookNode* temp = head;

                    while (temp->next != nullptr) {
                        temp = temp->next;
                    }

                    temp->next = newNode;
                }
            } catch (...) {
                continue;
            }
        }

        file.close();
    }
};

// =====================================
// 4. MAIN FUNCTION
// =====================================

int main() {
    Library library;
    int choice;

    do {
        cout << "\n\n";
        cout << "====================================\n";
        cout << "       LIBRARY MANAGEMENT SYSTEM    \n";
        cout << "====================================\n";

        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Delete Book\n";
        cout << "5. Update Book\n";
        cout << "6. Sort Books\n";
        cout << "7. Issue Book\n";
        cout << "8. Return Book\n";
        cout << "9. Reserve Book\n";
        cout << "10. Display Reservations\n";
        cout << "0. Exit\n";

        cout << "====================================\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                library.addBook();
                break;

            case 2:
                library.displayBooks();
                break;

            case 3:
                library.searchBook();
                break;

            case 4:
                library.deleteBook();
                break;

            case 5:
                library.updateBook();
                break;

            case 6:
                library.sortBooks();
                break;

            case 7:
                library.issueBook();
                break;

            case 8:
                library.returnBook();
                break;

            case 9:
                library.reserveBook();
                break;

            case 10:
                library.displayReservations();
                break;

            case 0:
                cout << "\nThank you for using Library System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 0);

    return 0;
}
