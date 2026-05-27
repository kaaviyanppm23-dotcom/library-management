#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Book
{
private:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:
    void addBook();
    void displayBook() const;
    int getBookID() const;
    char* getTitle();
    char* getAuthor();
    bool isIssued() const;
    void issueBook();
    void returnBook();
};

// Add Book
void Book::addBook()
{
    cout << "\nEnter Book ID: ";
    cin >> bookID;

    cin.ignore();

    cout << "Enter Book Title: ";
    cin.getline(title, 50);

    cout << "Enter Author Name: ";
    cin.getline(author, 50);

    issued = false;

    cout << "\nBook Added Successfully!\n";
}

// Display Book
void Book::displayBook() const
{
    cout << "\nBook ID      : " << bookID;
    cout << "\nTitle        : " << title;
    cout << "\nAuthor       : " << author;

    if(issued)
        cout << "\nStatus       : Issued";
    else
        cout << "\nStatus       : Available";

    cout << endl;
}

// Get Book ID
int Book::getBookID() const
{
    return bookID;
}

// Get Title
char* Book::getTitle()
{
    return title;
}

// Get Author
char* Book::getAuthor()
{
    return author;
}

// Check Issued Status
bool Book::isIssued() const
{
    return issued;
}

// Issue Book
void Book::issueBook()
{
    if(!issued)
    {
        issued = true;
        cout << "\nBook Issued Successfully!\n";
    }
    else
    {
        cout << "\nBook Already Issued!\n";
    }
}

// Return Book
void Book::returnBook()
{
    if(issued)
    {
        issued = false;
        cout << "\nBook Returned Successfully!\n";
    }
    else
    {
        cout << "\nBook Was Not Issued!\n";
    }
}

// Function Prototypes
void addBookRecord();
void displayAllBooks();
void searchByTitle();
void searchByAuthor();
void issueBookRecord();
void returnBookRecord();

int main()
{
    int choice;

    do
    {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search by Title\n";
        cout << "4. Search by Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            addBookRecord();
            break;

        case 2:
            displayAllBooks();
            break;

        case 3:
            searchByTitle();
            break;

        case 4:
            searchByAuthor();
            break;

        case 5:
            issueBookRecord();
            break;

        case 6:
            returnBookRecord();
            break;

        case 7:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while(choice != 7);

    return 0;
}

// Add Book to File
void addBookRecord()
{
    Book bk;

    ofstream outFile;
    outFile.open("library.dat", ios::binary | ios::app);

    bk.addBook();

    outFile.write(reinterpret_cast<char*>(&bk), sizeof(Book));

    outFile.close();
}

// Display All Books
void displayAllBooks()
{
    Book bk;

    ifstream inFile;
    inFile.open("library.dat", ios::binary);

    if(!inFile)
    {
        cout << "\nFile Not Found!\n";
        return;
    }

    while(inFile.read(reinterpret_cast<char*>(&bk), sizeof(Book)))
    {
        bk.displayBook();
    }

    inFile.close();
}

// Search by Title
void searchByTitle()
{
    Book bk;
    char searchTitle[50];
    bool found = false;

    cin.ignore();

    cout << "\nEnter Title to Search: ";
    cin.getline(searchTitle, 50);

    ifstream inFile("library.dat", ios::binary);

    while(inFile.read(reinterpret_cast<char*>(&bk), sizeof(Book)))
    {
        if(strcmp(bk.getTitle(), searchTitle) == 0)
        {
            bk.displayBook();
            found = true;
        }
    }

    inFile.close();

    if(!found)
    {
        cout << "\nBook Not Found!\n";
    }
}

// Search by Author
void searchByAuthor()
{
    Book bk;
    char searchAuthor[50];
    bool found = false;

    cin.ignore();

    cout << "\nEnter Author Name to Search: ";
    cin.getline(searchAuthor, 50);

    ifstream inFile("library.dat", ios::binary);

    while(inFile.read(reinterpret_cast<char*>(&bk), sizeof(Book)))
    {
        if(strcmp(bk.getAuthor(), searchAuthor) == 0)
        {
            bk.displayBook();
            found = true;
        }
    }

    inFile.close();

    if(!found)
    {
        cout << "\nNo Books Found by This Author!\n";
    }
}

// Issue Book
void issueBookRecord()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Issue: ";
    cin >> id;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    Book bk;

    while(file.read(reinterpret_cast<char*>(&bk), sizeof(Book)))
    {
        if(bk.getBookID() == id)
        {
            bk.issueBook();

            int pos = (-1) * static_cast<int>(sizeof(Book));
            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&bk), sizeof(Book));

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nBook Not Found!\n";
    }
}

// Return Book
void returnBookRecord()
{
    int id;
    bool found = false;

    cout << "\nEnter Book ID to Return: ";
    cin >> id;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    Book bk;

    while(file.read(reinterpret_cast<char*>(&bk), sizeof(Book)))
    {
        if(bk.getBookID() == id)
        {
            bk.returnBook();

            int pos = (-1) * static_cast<int>(sizeof(Book));
            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&bk), sizeof(Book));

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nBook Not Found!\n";
    }
}
