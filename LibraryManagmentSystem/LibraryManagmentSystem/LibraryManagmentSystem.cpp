
#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

//=========================================
// Book Class
//=========================================

class Book
{
private:
    string title;
    string author;
    bool available;

public:
    // Constructor
    Book(const string& t, const string& a)
        : title(t), author(a), available(true)
    {
    }

    // Getters
    string getTitle() const
    {
        return title;
    }

    string getAuthor() const
    {
        return author;
    }

    bool isAvailable() const
    {
        return available;
    }

    // Borrow and return
    void borrow()
    {
        available = false;
    }

    void returnBook()
    {
        available = true;
    }

    // Display book information
    void display() const
    {
        cout << "Title: " << title
            << " | Author: " << author
            << " | Status: "
            << (available ? "Available" : "Borrowed")
            << "\n";
    }
};


//=========================================
// Member Class
//=========================================

class Member
{
private:
    string name;
    vector<string> borrowedBooks;

public:
    Member(const string& n)
        : name(n)
    {
    }

    string getName() const
    {
        return name;
    }

    // Add a borrowed book to the member
    void borrowBook(const string& title)
    {
        borrowedBooks.push_back(title);
    }

    // Remove a returned book
    bool returnBook(const string& title)
    {
        for (int i = 0; i < borrowedBooks.size(); i++)
        {
            if (borrowedBooks[i] == title)
            {
                borrowedBooks.erase(borrowedBooks.begin() + i);
                return true;
            }
        }

        return false;
    }

    // Display member's borrowed books
    void displayBorrowedBooks() const
    {
        cout << "Member: " << name << "\n";
        cout << "Borrowed books: ";

        if (borrowedBooks.empty())
        {
            cout << "None";
        }
        else
        {
            for (int i = 0; i < borrowedBooks.size(); i++)
            {
                if (i > 0)
                    cout << ", ";

                cout << borrowedBooks[i];
            }
        }

        cout << "\n";
    }
};


//=========================================
// Find Book by Title
//=========================================

int findBookByTitle(const vector<Book>& books, const string& title)
{
    for (int i = 0; i < books.size(); i++)
    {
        if (books[i].getTitle() == title)
        {
            return i;
        }
    }

    return -1;
}


//=========================================
// Find Member by Name
//=========================================

int findMember(const vector<Member>& members, const string& name)
{
    for (int i = 0; i < members.size(); i++)
    {
        if (members[i].getName() == name)
        {
            return i;
        }
    }

    return -1;
}


//=========================================
// Add Book
//=========================================

void addBook(vector<Book>& books)
{
    string title, author;

    cout << "Enter book title: ";
    getline(cin, title);

    cout << "Enter author: ";
    getline(cin, author);

    if (title.empty() || author.empty())
    {
        cout << "Title and author cannot be empty.\n";
        return;
    }

    if (findBookByTitle(books, title) != -1)
    {
        cout << "A book with this title already exists.\n";
        return;
    }

    books.push_back(Book(title, author));

    cout << "Book \"" << title << "\" added.\n";
}


//=========================================
// Remove Book
//=========================================

void removeBook(vector<Book>& books)
{
    string title;

    cout << "Enter book title to remove: ";
    getline(cin, title);

    int index = findBookByTitle(books, title);

    if (index == -1)
    {
        cout << "Book not found.\n";
        return;
    }

    if (!books[index].isAvailable())
    {
        cout << "Cannot remove a borrowed book. Return it first.\n";
        return;
    }

    books.erase(books.begin() + index);

    cout << "Book \"" << title << "\" removed.\n";
}


//=========================================
// Borrow Book
//=========================================

void borrowBook(vector<Book>& books, vector<Member>& members)
{
    string memberName, title;

    cout << "Enter member name: ";
    getline(cin, memberName);

    cout << "Enter book title to borrow: ";
    getline(cin, title);

    int bookIndex = findBookByTitle(books, title);

    if (bookIndex == -1)
    {
        cout << "Book not found.\n";
        return;
    }

    if (!books[bookIndex].isAvailable())
    {
        cout << "This book is already borrowed.\n";
        return;
    }

    int memberIndex = findMember(members, memberName);

    // Create a member if they don't exist yet
    if (memberIndex == -1)
    {
        members.push_back(Member(memberName));
        memberIndex = members.size() - 1;
    }

    // Update both objects
    books[bookIndex].borrow();
    members[memberIndex].borrowBook(title);

    cout << "\"" << title << "\" borrowed successfully by "
        << memberName << ".\n";
}


//=========================================
// Return Book
//=========================================

void returnBook(vector<Book>& books, vector<Member>& members)
{
    string memberName, title;

    cout << "Enter member name: ";
    getline(cin, memberName);

    cout << "Enter book title to return: ";
    getline(cin, title);

    int bookIndex = findBookByTitle(books, title);
    int memberIndex = findMember(members, memberName);

    if (bookIndex == -1 || memberIndex == -1)
    {
        cout << "Book or member not found.\n";
        return;
    }

    if (books[bookIndex].isAvailable())
    {
        cout << "This book is not currently borrowed.\n";
        return;
    }

    if (!members[memberIndex].returnBook(title))
    {
        cout << "This member did not borrow this book.\n";
        return;
    }

    books[bookIndex].returnBook();

    cout << "\"" << title << "\" returned successfully.\n";
}


//=========================================
// Search Book
//=========================================

void searchBook(const vector<Book>& books)
{
    string keyword;
    bool found = false;

    cout << "Enter title or author to search: ";
    getline(cin, keyword);

    for (const Book& book : books)
    {
        if (book.getTitle().find(keyword) != string::npos ||
            book.getAuthor().find(keyword) != string::npos)
        {
            book.display();
            found = true;
        }
    }

    if (!found)
    {
        cout << "No matching books found.\n";
    }
}


//=========================================
// Display All Books
//=========================================

void displayAllBooks(const vector<Book>& books)
{
    if (books.empty())
    {
        cout << "The library has no books.\n";
        return;
    }

    cout << "\n=== Library Catalog ===\n";

    for (const Book& book : books)
    {
        book.display();
    }
}


//=========================================
// Display Members
//=========================================

void displayMembers(const vector<Member>& members)
{
    if (members.empty())
    {
        cout << "There are no members yet.\n";
        return;
    }

    cout << "\n=== Members ===\n";

    for (const Member& member : members)
    {
        member.displayBorrowedBooks();
        cout << "\n";
    }
}


//=========================================
// Main Function
//=========================================

int main()
{
    vector<Book> books;
    vector<Member> members;

    int choice;

    do
    {
        cout << "\n=== Library Management System ===\n";
        cout << "1. Add Book\n";
        cout << "2. Remove Book\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book\n";
        cout << "6. Display All Books\n";
        cout << "7. Display Members\n";
        cout << "8. Exit\n";

        cout << "Choose an option: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            addBook(books);
            break;

        case 2:
            removeBook(books);
            break;

        case 3:
            borrowBook(books, members);
            break;

        case 4:
            returnBook(books, members);
            break;

        case 5:
            searchBook(books);
            break;

        case 6:
            displayAllBooks(books);
            break;

        case 7:
            displayMembers(members);
            break;

        case 8:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid option. Choose from 1 to 8.\n";
        }

    } while (choice != 8);

    return 0;
}
