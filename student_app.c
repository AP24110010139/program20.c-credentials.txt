#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool isAvailable;

    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        this->isAvailable = true;
    }
};

class Library {
private:
    vector<Book> books; 

public:
    void addBook() {
        int id;
        string title, author;

        cout << "\n--- Enter Book Details ---\n";
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore(); 
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);

        Book newBook(id, title, author);
        books.push_back(newBook);
        cout << ">> Book Added Successfully!\n";
    }

    void displayBooks() {
        if (books.empty()) {
            cout << "\n>> No books available in the library.\n";
            return;
        }

        cout << "\n------------------------------------------------\n";
        cout << "ID\tTitle\t\tAuthor\t\tStatus\n";
        cout << "------------------------------------------------\n";
        for (const auto& book : books) {
            cout << book.id << "\t" 
                 << book.title << "\t\t" 
                 << book.author << "\t\t" 
                 << (book.isAvailable ? "Available" : "Issued") << endl;
        }
        cout << "------------------------------------------------\n";
    }

    void searchBook() {
        int searchID;
        bool found = false;
        cout << "\nEnter Book ID to Search: ";
        cin >> searchID;

        for (const auto& book : books) {
            if (book.id == searchID) {
                cout << "\n>> Book Found!\n";
                cout << "Title: " << book.title << "\n";
                cout << "Author: " << book.author << "\n";
                cout << "Status: " << (book.isAvailable ? "Available" : "Issued") << "\n";
                found = true;
                break;
            }
        }
        if (!found) cout << "\n>> Book not found.\n";
    }

    void issueBook() {
        int issueID;
        cout << "\nEnter Book ID to Issue: ";
        cin >> issueID;

        for (auto& book : books) {
            if (book.id == issueID) {
                if (book.isAvailable) {
                    book.isAvailable = false;
                    cout << "\n>> Book issued successfully!\n";
                } else {
                    cout << "\n>> Sorry, this book is already issued.\n";
                }
                return;
            }
        }
        cout << "\n>> Book ID not found.\n";
    }

    void returnBook() {
        int returnID;
        cout << "\nEnter Book ID to Return: ";
        cin >> returnID;

        for (auto& book : books) {
            if (book.id == returnID) {
                if (!book.isAvailable) {
                    book.isAvailable = true;
                    cout << "\n>> Book returned successfully!\n";
                } else {
                    cout << "\n>> This book was not issued.\n";
                }
                return;
            }
        }
        cout << "\n>> Book ID not found.\n";
    }
};

int main() {
    Library lib;
    int choice;

    while (true) {
        cout << "\n=== LIBRARY MANAGEMENT SYSTEM ===\n";
        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.displayBooks(); break;
            case 3: lib.searchBook(); break;
            case 4: lib.issueBook(); break;
            case 5: lib.returnBook(); break;
            case 6: 
                cout << "Exiting system. Goodbye!\n";
                return 0;
            default: 
                cout << "Invalid choice! Please try again.\n";
        }
    }
    return 0;
}
