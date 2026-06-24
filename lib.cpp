#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
using namespace std;
class Book {
public:
    int id;
    string title;
    string author;
    bool issued;
    Book() {}
    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        issued = false;
    }
    void displayBook() {
        cout << "\nBook ID: " << id;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available") << endl;
    }
};

class Member {
public:
    int id;
    string name;

    Member() {}

    Member(int i, string n) {
        id = i;
        name = n;
    }

    void displayMember() {
        cout << "\nMember ID: " << id;
        cout << "\nName: " << name << endl;
    }
};
class Library {

    vector<Book> books;
    vector<Member> members;

public:
    Library() {
        loadData();
    }

    void addBook() {

        int id;
        string title, author;

        cout << "Enter Book ID: ";
        cin >> id;
        for(auto &b : books) {
            if(b.id == id) {
                cout << "Error: Book with this ID already exists\n";
                return;
            }
        }

        cout << "Enter Book Title: ";
        cin.ignore();
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);
        if(title.empty() || author.empty()) {
            cout << "Error: Title and Author cannot be empty\n";
            return;
        }

        books.push_back(Book(id, title, author));

        cout << "Book Added Successfully\n";
    }
    void addMember() {

        int id;
        string name;

        cout << "Enter Member ID: ";
        cin >> id;
        for(auto &m : members) {
            if(m.id == id) {
                cout << "Error: Member with this ID already exists\n";
                return;
            }
        }

        cout << "Enter Member Name: ";
        cin.ignore();
        getline(cin, name);
        if(name.empty()) {
            cout << "Error: Member name cannot be empty\n";
            return;
        }

       members.push_back(Member(id, name));

        cout << "Member Added Successfully\n";
    }
    void displayBooks() {

        if(books.empty()) {
            cout << "No Books Available\n";
            return;
        }

        for(auto &b : books)
            b.displayBook();
    }
    void displayMembers(){

        if(members.empty()) {
            cout << "No Members Available\n";
            return;
        }

        for(auto &m : members)
            m.displayMember();

    }
    void searchBook(){

        string key;

        cout << "Enter title or author to search: ";
        cin.ignore();
        getline(cin, key);

        if(key.empty()) {
            cout << "Error: Search key cannot be empty\n";
            return;
        }

        bool found = false;

        for(auto &b : books){

            if(b.title == key || b.author == key){

                b.displayBook();
                found = true;
            }
        }
        if(!found)
            cout << "Book Not Found\n";
    }
    void issueBook(){

        int id;

        cout << "Enter Book ID to issue: ";
        cin >> id;

        for(auto &b : books){

            if(b.id == id){

                if(!b.issued){

                    b.issued = true;
                    cout << "Book Issued Successfully\n";

                }
                else
                    cout << "Book Already Issued\n";

                return;
            }
        }


        cout << "Book Not Found\n";
    }

    void returnBook(){

        int id;

        cout << "Enter Book ID to return: ";
        cin >> id;


        for(auto &b : books){

            if(b.id == id){

                if(b.issued){

                    b.issued = false;
                    cout << "Book Returned Successfully\n";

                }
                else
                    cout << "Book was not issued\n";

                return;
            }
        }


        cout << "Book Not Found\n";
    }


    void loadData(){

        ifstream file("library.txt");

        if(!file.is_open()) {
            return; 
        }
        string line;
        while(getline(file, line)) {
            if(line.empty()) continue;

            stringstream ss(line);
            int id, issued;
            string title, author;

            if(ss >> id >> title >> author >> issued) {
                Book b(id, title, author);
                b.issued = (bool)issued;
                books.push_back(b);
            }
        }

        file.close();
    }
    void saveData(){

        ofstream file("library.txt");

        if(!file.is_open()) {
            cout << "Error: Unable to open file for saving\n";
            return;
        }
        for(auto &b : books){

            file << b.id << " "
                << b.title << " "
                << b.author << " "
                << b.issued << endl;
        }
        file.close();

        cout << "Data Saved Successfully\n";
    }
};
int main(){
    Library lib;
    int choice;
    do{

        cout << "\n===== Library Management System =====";

        cout << "\n1. Add Book";
        cout << "\n2. Add Member";
        cout << "\n3. Display Books";
        cout << "\n4. Display Members";
        cout << "\n5. Search Book";
        cout << "\n6. Issue Book";
        cout << "\n7. Return Book";
        cout << "\n8. Save Data";
        cout << "\n9. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;
        switch(choice){
         case 1:
            lib.addBook();
            break;

        case 2:
            lib.addMember();
            break;

        case 3:
            lib.displayBooks();
            break;

        case 4:
            lib.displayMembers();
            break;

        case 5:
            lib.searchBook();
            break;

        case 6:
            lib.issueBook();
            break;

        case 7:
            lib.returnBook();
            break;

        case 8:
            lib.saveData();
            break;

        case 9:
            cout << "Exiting System...";
            break;

        default:
            cout << "Invalid Choice";

        }


    }while(choice != 9);

    return 0;
}